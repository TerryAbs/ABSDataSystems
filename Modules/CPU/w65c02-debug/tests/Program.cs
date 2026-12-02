using System.Text;
using System.Text.Json.Nodes;
using W65C02DebugAdapter;

int passed = 0;
void Check(bool condition, string description)
{
    if (!condition) throw new Exception(description);
    passed++;
}
void Reject(Action action, string description)
{
    try { action(); }
    catch (Exception ex) when (ex is FormatException or IOException or ArgumentException)
    { passed++; return; }
    throw new Exception(description);
}
string Record(ushort address, params byte[] data)
{
    var bytes = new List<byte> { (byte)(data.Length + 3), (byte)(address >> 8), (byte)address };
    bytes.AddRange(data);
    bytes.Add(unchecked((byte)~bytes.Sum(b => (int)b)));
    return "S1" + Convert.ToHexString(bytes.ToArray());
}

var calls = new List<string>();
using var link = new SerialLink(command =>
{
    calls.Add(command);
    var parts = command.Split(' ');
    return parts[0] == "READMEMORY"
        ? string.Join(' ', Enumerable.Repeat("AA", Convert.ToInt32(parts[2], 16))) : "";
});
Check(link.ReadMemory(0x8000, 129).Length == 129, "chunked read size");
Check(calls.SequenceEqual(new[] { "READMEMORY 8000 0040", "READMEMORY 8040 0040", "READMEMORY 8080 0001" }), "firmware read limit");
calls.Clear();
Reject(() => link.ReadMemory(0xFFFF, 2), "reject address wrap");
Reject(() => link.ReadMemory(0, -1), "reject negative count");
Check(calls.Count == 0, "invalid reads send nothing");
Check(link.ReadMemory(0, 0).Length == 0 && calls.Count == 0, "empty read sends nothing");
link.WriteMemory(0x201, Enumerable.Range(0, 17).Select(i => (byte)i).ToArray());
Check(calls.Count == 2 && calls[1] == "WRITEBUFFER 0211 10", "unaligned RAM write has exact tail");
Reject(() => link.WriteMemory(0x7FEF, new byte[2]), "reject peripheral writes");
Reject(() => link.WriteMemory(0x8000, new byte[1]), "reject debug flash writes");

calls.Clear();
foreach (var invalid in new[] { "S10480000100", "S1048000", "S20B00000001020304050607D0", Record(0x7FFF, 1), Record(0xFFFF, 1, 2), Record(0x8000, 1) + "\n" + Record(0x8000, 2) })
    Reject(() => link.ProgramRom(invalid), "invalid image rejected before erase");
Check(calls.Count == 0, "invalid ROM image never erases");

var memory = new Dictionary<int, byte>();
using var programmer = new SerialLink(command =>
{
    calls.Add(command);
    var p = command.Split(' ');
    if (p[0] == "WRITEBUFFER")
    {
        int address = Convert.ToInt32(p[1], 16);
        for (int i = 2; i < p.Length; i++) memory[address + i - 2] = Convert.ToByte(p[i], 16);
    }
    if (p[0] == "READMEMORY")
    {
        int address = Convert.ToInt32(p[1], 16), count = Convert.ToInt32(p[2], 16);
        return string.Join(' ', Enumerable.Range(address, count).Select(a => memory[a].ToString("X2")));
    }
    return "";
});
programmer.ProgramRom(Record(0x8000, 1, 2, 3) + "\n" + Record(0x8003, 4) + "\n" + Record(0xFFFE, 0x00, 0x80));
Check(calls.Take(8).SequenceEqual(Enumerable.Range(0, 8).Select(i => $"ERASESECTOR {i:X1}")) &&
    !calls.Contains("ERASEPART"), "ROM flash only erases eight CPU-window sectors");
Check(calls.Contains("WRITEBUFFER FFFE 00 80"), "vector write is not padded past FFFF");
Check(memory.Count == 6 && !memory.ContainsKey(0), "sparse ROM records preserved");
Check(calls.Count(c => c.StartsWith("READMEMORY")) == 3, "programming is read-back verified");
calls.Clear();
programmer.ProgramRom(Record(0x0200, 0, 0) + "\n" + Record(0x8000, 1));
Check(!calls.Any(c => c.StartsWith("WRITEBUFFER 0200")) && calls.Contains("WRITEBUFFER 8000 01"),
    "WDC RAM data record is skipped when flashing ROM");
using var badVerify = new SerialLink(c => c.StartsWith("READMEMORY") ? "FF" : "");
Reject(() => badVerify.ProgramRom(Record(0x8000, 1)), "verification mismatch fails");

int exchanges = 0;
using var timeout = new SerialLink(c => { exchanges++; throw new TimeoutException(); });
Reject(timeout.Reset, "timeout reported");
Reject(timeout.Reset, "desynchronized transport cannot retry");
Check(exchanges == 1, "late response cannot contaminate next transaction");
using var failure = new SerialLink(c => "Failed Write Buffer");
Reject(failure.Reset, "legacy mixed-case firmware error detected");
using var shortRead = new SerialLink(c => "AA");
Reject(() => shortRead.ReadMemory(0x8000, 2), "short read rejected");
using var statusLink = new SerialLink(c => c == "DEBUGSTATUS" ? "BREAK FF1C" : "");
Check(statusLink.GetDebugStatus() == new DebugStatus("BREAK", 0xFF1C), "hardware breakpoint status decoded");

calls.Clear();
using var registers = new SerialLink(c =>
{
    calls.Add(c);
    return c switch
    {
        "READREGISTER" => "11 22 33 FE 00",
        "READBYTE 01FF" => "24",
        "READBYTE 0100" => "34",
        "READBYTE 0101" => "12",
        "WRITEBYTE 00F4 01" => "",
        _ => throw new Exception("Wrong stack address: " + c),
    };
});
Check(registers.ReadRegisters() == new Registers(0x11, 0x22, 0x33, 1, 0x1234, 0x24), "stack wraps inside page one");

using var session = new W65C02DebugSession();
using var output = new MemoryStream();
var dap = new DapServer(Stream.Null, output, session.HandleRequest);
session.HandleRequest(dap, "initialize", 1, null);
session.HandleRequest(dap, "unknown", 2, null);
var wire = Encoding.UTF8.GetString(output.ToArray());
Check(wire.Contains("\"success\":false") && wire.Contains("Unsupported request"), "unknown DAP request fails");
Check(!wire.Contains("\"event\":\"initialized\""), "initialize does not race launch symbol loading");
Check(wire.Contains("\"supportsRestartRequest\":false"), "unsupported restart not advertised");
foreach (var length in new[] { "-1", "1048577" })
{
    using var input = new MemoryStream(Encoding.ASCII.GetBytes($"Content-Length: {length}\r\n\r\n"));
    Reject(new DapServer(input, Stream.Null, (_, _, _, _) => { }).Run, "invalid DAP length rejected");
}
Reject(() => session.HandleRequest(dap, "readMemory", 3, JsonNode.Parse("{\"memoryReference\":\"FFFF\",\"offset\":1,\"count\":1}")), "DAP offset cannot wrap address");

// Stack traces use DEBUGSTATUS; registers are captured (NMI) at most once per
// stop. A simulated capture executes the 2-byte instruction at the PC.
ushort simPc = 0xFF1F;
int captures = 0;
using var simLink = new SerialLink(c =>
{
    switch (c)
    {
        case "DEBUGSTATUS": return $"HALT {simPc:X4}";
        case "STEP": simPc++; return "";
        case "READREGISTER": captures++; return "FF FF F7 FC 00";
        case "READBYTE 01FD": return "A4";
        case "READBYTE 01FE": return ((byte)(simPc + 2)).ToString("X2");
        case "READBYTE 01FF": return ((byte)((simPc + 2) >> 8)).ToString("X2");
        case "WRITEBYTE 00F4 01": simPc += 2; return "";
        default: throw new Exception("Unexpected command: " + c);
    }
});
using var simSession = new W65C02DebugSession(simLink);
using var simOut = new MemoryStream();
var simDap = new DapServer(Stream.Null, simOut, simSession.HandleRequest);
simSession.HandleRequest(simDap, "initialize", 1, JsonNode.Parse("{\"supportsInvalidatedEvent\":true}"));
simSession.HandleRequest(simDap, "stackTrace", 2, null);
Check(captures == 0, "stack trace does not capture registers");
Check(Encoding.UTF8.GetString(simOut.ToArray()).Contains("PC=$FF1F"), "stack trace PC comes from DEBUGSTATUS");
simSession.HandleRequest(simDap, "variables", 3, JsonNode.Parse("{\"variablesReference\":2}"));
Check(captures == 0, "bus view does not capture registers");
simSession.HandleRequest(simDap, "variables", 4, JsonNode.Parse("{\"variablesReference\":1}"));
simSession.HandleRequest(simDap, "variables", 5, JsonNode.Parse("{\"variablesReference\":1}"));
var simWire = Encoding.UTF8.GetString(simOut.ToArray());
Check(captures == 1, "registers captured once per stop");
Check(simWire.Contains("\"event\":\"invalidated\"") && simWire.Contains("now at $FF21"), "capture that moved the CPU refreshes the stack");
simSession.HandleRequest(simDap, "next", 6, null);
simSession.HandleRequest(simDap, "variables", 7, JsonNode.Parse("{\"variablesReference\":1}"));
Check(captures == 2, "a new stop captures registers again");

// Map-file names: CODE stops at _END_CODE; startup/NMI code and ABSOLUTES are named.
var mapPath = Path.GetTempFileName();
File.WriteAllText(mapPath, string.Join('\n',
    "Section CODE:", "\t00008000 _BEG_CODE", "\t00008b17 _main", "\t00008ce0 ~cpyx", "\t00008d17 _END_CODE", "",
    "Section UDATA:", "\t00000202 _BEG_UDATA", "\t00000206 _Drivers", "\t0000168f _END_UDATA", "",
    "Section startup:", "\t0000ff1a _BEG_STARTUP", "\t0000ffe6 _END_STARTUP", "",
    "Section nmi_code:", "\t0000ffe6 _BEG_NMI_CODE", "\t0000ffe6 NMI_Handler", "\t0000fffa _END_NMI_CODE", "",
    "ABSOLUTES:", "\t0000ff1a _START", "\t0000ff8d IRQ", ""));
var map = MapFile.Load(mapPath);
File.Delete(mapPath);
Check(map.FunctionForAddress(0x8B20) == ("_main", 9), "CODE symbol with offset");
Check(map.FunctionForAddress(0xFF1F) == ("_START", 5), "startup code named from ABSOLUTES, not ~cpyx");
Check(map.FunctionForAddress(0xFFE8) == ("NMI_Handler", 2), "NMI handler named");
Check(map.FunctionForAddress(0x8E00) is null, "address past _END_CODE is not attributed to CODE");
Check(map.DataSymbols.Select(s => s.Name).SequenceEqual(new[] { "_Drivers" }), "data symbols unchanged");
Console.WriteLine($"PASS: {passed} regression checks");
