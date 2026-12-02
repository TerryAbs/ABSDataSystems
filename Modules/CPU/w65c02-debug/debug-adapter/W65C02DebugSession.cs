using System.Text.Json.Nodes;

namespace W65C02DebugAdapter;

public sealed class W65C02DebugSession : IDisposable
{
    private readonly SerialLink _serial;
    private CancellationTokenSource? _pollCancellation;

    // Each "stopped" event starts a new stop. Registers are captured at most
    // once per stop: READREGISTER uses the BIOS NMI monitor, and because the
    // 65C02 only takes an NMI after the current instruction, a capture also
    // executes the instruction at the stopped PC.
    private int _stopId;
    private int _registersStopId = -1;
    private Registers? _registers;
    private bool _clientSupportsInvalidated;

    public W65C02DebugSession() : this(new SerialLink()) { }
    internal W65C02DebugSession(SerialLink serial) => _serial = serial;
    private bool _stopOnEntry = true;
    private ushort? _temporaryBreakpoint;
    private SymbolTable? _symbols;
    private MapFile? _map;

    // Armed breakpoints, keyed by (fileIndex, sourceLine) -> address.
    // Rebuilt per-file each time VS Code sends setBreakpoints for that file.
    private readonly Dictionary<(int file, int line), int> _breakpoints = new();

    private const int ThreadId = 1; // DAP requires >=1 thread even for a single CPU core

    public void HandleRequest(DapServer dap, string command, int requestSeq, JsonNode? args)
    {
        switch (command)
        {
            case "initialize":
                _clientSupportsInvalidated = args?["supportsInvalidatedEvent"]?.GetValue<bool>() ?? false;
                dap.SendResponse(requestSeq, command, new
                {
                    supportsConfigurationDoneRequest = true,
                    supportsReadMemoryRequest = true,
                    supportsWriteMemoryRequest = true,
                    supportsRestartRequest = false,
                });
                break;

            case "launch":
                Launch(dap, requestSeq, args);
                break;

            case "setBreakpoints":
                SetBreakpoints(dap, requestSeq, args);
                break;

            case "configurationDone":
                dap.SendResponse(requestSeq, command);
                if (_stopOnEntry)
                {
                    // After HOSTRESET no opcode fetch has been seen yet. One
                    // step runs the reset sequence and stops at the first
                    // instruction (the reset vector), so the PC is known.
                    _serial.SingleStep();
                    SendStopped(dap, "entry");
                }
                else StartRunning(dap);
                break;

            case "threads":
                dap.SendResponse(requestSeq, command, new
                {
                    threads = new[] { new { id = ThreadId, name = "W65C02" } }
                });
                break;

            case "stackTrace":
                StackTrace(dap, requestSeq);
                break;

            case "scopes":
                dap.SendResponse(requestSeq, command, new
                {
                    scopes = new[]
                    {
                        // Expensive: capturing registers executes the current
                        // instruction, so only do it when the user expands it.
                        new { name = "Registers", variablesReference = 1, expensive = true },
                        new { name = "Bus", variablesReference = 2, expensive = false },
                        new { name = "Globals", variablesReference = 3, expensive = false },
                    }
                });
                break;

            case "variables":
                Variables(dap, requestSeq, args);
                break;

            case "stepIn":
            case "next": // Step Over and Step Into are identical here — one
                         // hardware instruction step goes wherever that
                         // instruction leads, including into a JSR target.
                _serial.SingleStep();
                dap.SendResponse(requestSeq, command);
                SendStopped(dap, "step");
                break;

            case "stepOut":
                StepOut(dap, requestSeq);
                break;

            case "continue":
                StartRunning(dap);
                dap.SendResponse(requestSeq, command, new { allThreadsContinued = true });
                break;

            case "pause":
                _serial.Halt();
                StopPolling();
                RestoreBreakpoint();
                dap.SendResponse(requestSeq, command);
                SendStopped(dap, "pause");
                break;

            case "readMemory":
                ReadMemory(dap, requestSeq, args);
                break;

            case "writeMemory":
                WriteMemory(dap, requestSeq, args);
                break;

            case "disconnect":
            case "terminate":
                StopPolling();
                _serial.Dispose();
                dap.SendResponse(requestSeq, command);
                dap.SendEvent("terminated");
                break;

            default:
                // Unhandled requests must still get a response or VS Code will hang waiting.
                dap.SendErrorResponse(requestSeq, command, "Unsupported request: " + command);
                break;
        }
    }

    /// <summary>
    /// "Run until the current function returns." Reads the return address
    /// JSR left on the stack, arms a temporary breakpoint there, continues,
    /// then restores whatever breakpoint the user actually had set.
    ///
    /// SIMPLIFICATION: assumes the return address is sitting at the TOP of
    /// the stack right now — true immediately after stepping into a call,
    /// but not guaranteed if the current function has since done its own
    /// PHA/pushes without popping them back off. Good enough for the common
    /// case; a fully general version would need to track the SP at function
    /// entry rather than reading the top of stack at arbitrary points.
    /// Also: since Continue() doesn't yet block-and-report asynchronously
    /// (see SerialLink remarks), the original breakpoint is restored right
    /// away rather than after an actual confirmed stop.
    /// </summary>
    private void StepOut(DapServer dap, int requestSeq)
    {
        var regs = CapturedRegisters(dap);
        ushort frame = (ushort)(0x0100 + (byte)(regs.SP + 1));
        var stackBytes = new[] { _serial.ReadMemory(frame, 1)[0],
            _serial.ReadMemory((ushort)(0x0100 + (byte)(regs.SP + 2)), 1)[0] };
        ushort returnAddress = (ushort)(((stackBytes[1] << 8) | stackBytes[0]) + 1);

        _temporaryBreakpoint = returnAddress;
        _serial.SetBreakpointAddress(returnAddress);
        StartRunning(dap);
        dap.SendResponse(requestSeq, "stepOut");
    }

    private void StartRunning(DapServer dap)
    {
        StopPolling();
        _serial.Continue();
        var cancellation = new CancellationTokenSource();
        _pollCancellation = cancellation;
        _ = Task.Run(async () =>
        {
            try
            {
                while (!cancellation.IsCancellationRequested)
                {
                    await Task.Delay(50, cancellation.Token);
                    var status = _serial.GetDebugStatus();
                    if (status.State == "RUN") continue;
                    if (cancellation.IsCancellationRequested) break;
                    RestoreBreakpoint();
                    SendStopped(dap, status.State == "BREAK" ? "breakpoint" : "pause");
                    break;
                }
            }
            catch (OperationCanceledException) { }
            catch (Exception ex)
            {
                if (!cancellation.IsCancellationRequested)
                    dap.SendEvent("output", new { category = "stderr", output = $"Debug status polling failed: {ex.Message}\n" });
            }
        });
    }

    private void SendStopped(DapServer dap, string reason)
    {
        _stopId++;
        dap.SendEvent("stopped", new { reason, threadId = ThreadId });
    }

    /// <summary>
    /// Address of the opcode the CPU is stopped at, from the firmware's SYNC
    /// capture (DEBUGSTATUS). Reading it does not disturb the CPU.
    /// </summary>
    private ushort? CurrentPc() => _serial.GetDebugStatus().Address;

    /// <summary>
    /// CPU registers for the current stop, captured through the NMI monitor
    /// on first use and cached until the next stop. The capture executes the
    /// instruction at the stopped PC, so afterwards the CPU is at regs.PC;
    /// the client is told to refresh its stack view.
    /// </summary>
    private Registers CapturedRegisters(DapServer dap)
    {
        if (_registers is Registers cached && _registersStopId == _stopId) return cached;
        var before = CurrentPc();
        var regs = _serial.ReadRegisters();
        _registers = regs;
        _registersStopId = _stopId;
        string note = before is ushort pc && pc != regs.PC
            ? $"Register capture executed the instruction at ${pc:X4}; the CPU is now at ${regs.PC:X4}.\n"
            : "";
        if (note.Length > 0)
        {
            if (_clientSupportsInvalidated)
                dap.SendEvent("invalidated", new { areas = new[] { "stacks" }, threadId = ThreadId });
            dap.SendEvent("output", new { category = "console", output = note });
        }
        return regs;
    }

    private void StopPolling()
    {
        _pollCancellation?.Cancel();
        _pollCancellation = null;
    }

    private void RestoreBreakpoint()
    {
        if (_temporaryBreakpoint is null) return;
        _temporaryBreakpoint = null;
        _serial.SetBreakpointAddress(_breakpoints.Count > 0 ? (ushort)_breakpoints.Values.First() : null);
    }

    public void Dispose()
    {
        StopPolling();
        _serial.Dispose();
    }

    private void Launch(DapServer dap, int requestSeq, JsonNode? args)
    {
        var port = args?["port"]?.GetValue<string>() ?? throw new InvalidOperationException("launch: 'port' required");
        var baud = args?["baudRate"]?.GetValue<int>() ?? 115200;
        var dbgFile = args?["listing"]?.GetValue<string>(); // launch.json still calls this "listing" — it's the .dbg path
        var mapFile = args?["map"]?.GetValue<string>();
        var rom = args?["rom"]?.GetValue<string>();
        _stopOnEntry = args?["stopOnEntry"]?.GetValue<bool>() ?? true;

        try
        {
        _serial.Connect(port, baud);
        }
        catch (Exception ex)
        {
            dap.SendEvent("output", new
            {
                category = "console",
                output = $"Serial connect FAILED on {port}: {ex.Message}\n" +
                         "(UnauthorizedAccessException usually means another process/debug session already has this port open — check Task Manager for a leftover W65C02DebugAdapter process, and any other serial terminal app.)\n"
            });
            throw;
        }
        _serial.Reset();

        // Non-destructive smoke test: prove the serial round-trip works
        // before doing anything else. Shows up in the Debug Console.
        try
        {
            var testAddr = args?["testReadAddress"]?.GetValue<string>() ?? "8000";
            ushort addr = Convert.ToUInt16(testAddr, 16);
            var bytes = _serial.ReadMemory(addr, 16);
            var hex = string.Join(' ', bytes.Select(b => b.ToString("X2")));
            dap.SendEvent("output", new
            {
                category = "console",
                output = $"Diagnostic read OK — ${addr:X4}: {hex}\n"
            });
        }
        catch (Exception ex)
        {
            dap.SendEvent("output", new
            {
                category = "console",
                output = $"Diagnostic read FAILED: {ex.Message}\n"
            });
        }

        if (rom is not null)
        {
            var s19Text = File.ReadAllText(rom);
            _serial.ProgramRom(s19Text, msg =>
                dap.SendEvent("output", new { category = "console", output = msg + "\n" }));
            _serial.Reset();
        }

        if (dbgFile is not null)
            _symbols = SymbolTable.Load(dbgFile);

        if (mapFile is not null)
            _map = MapFile.Load(mapFile);

        dap.SendResponse(requestSeq, "launch");
        dap.SendEvent("initialized");
    }

    private void SetBreakpoints(DapServer dap, int requestSeq, JsonNode? args)
    {
        var sourcePath = args?["source"]?["path"]?.GetValue<string>();
        var breakpoints = args?["breakpoints"]?.AsArray();
        var actual = new List<object>();

        int? fileIndex = sourcePath is not null ? _symbols?.FileIndexForPath(sourcePath) : null;

        // Clear this file's previously armed breakpoints before re-adding —
        // VS Code sends the FULL set for a file on every setBreakpoints call.
        if (fileIndex is int fi)
            foreach (var key in _breakpoints.Keys.Where(k => k.file == fi).ToList())
                _breakpoints.Remove(key);

        if (breakpoints is not null && fileIndex is int validFile)
        {
            foreach (var bp in breakpoints)
            {
                int line = bp!["line"]!.GetValue<int>();
                var address = _symbols!.AddressForLine(validFile, line);
                if (address is int addr && _breakpoints.Count == 0)
                {
                    _breakpoints[(validFile, line)] = addr;
                    actual.Add(new { verified = true, line });
                }
                else if (address is int)
                {
                    actual.Add(new { verified = false, line, message = "Only one hardware breakpoint is supported" });
                }
                else
                {
                    actual.Add(new { verified = false, line, message = "No code generated for this line" });
                }
            }
        }
        else if (sourcePath is not null)
        {
            // File not found in the debug info at all (e.g. a header, or symbols.dbg not loaded yet)
            foreach (var bp in breakpoints ?? new JsonArray())
                actual.Add(new { verified = false, line = bp!["line"]!.GetValue<int>(), message = "File not in symbols.dbg" });
        }

        // Firmware has one SYNC address comparator.
        _serial.SetBreakpointAddress(_breakpoints.Count > 0 ? (ushort)_breakpoints.Values.First() : null);

        dap.SendResponse(requestSeq, "setBreakpoints", new { breakpoints = actual });
    }

    private void StackTrace(DapServer dap, int requestSeq)
    {
        // PC from DEBUGSTATUS: no NMI capture, so showing the stack does not
        // change where the CPU is.
        if (CurrentPc() is not ushort pc)
        {
            dap.SendResponse(requestSeq, "stackTrace", new
            {
                stackFrames = new[] { new { id = 0, name = "PC unknown (no opcode fetch seen yet)", line = 0, column = 0 } },
                totalFrames = 1
            });
            return;
        }
        var loc = _symbols?.SourceForAddress(pc);

        string sourceName = "unknown";
        string sourcePath = "";
        int line = 0;

        if (loc is (int fileIndex, int sourceLine) && _symbols!.Files.TryGetValue(fileIndex, out var path))
        {
            sourcePath = path;
            sourceName = Path.GetFileName(path);
            line = sourceLine;
        }

        // Prefer a real function name + offset from the .map file over a bare
        // hex PC — this is what turns "PC=$85B2" into something you can
        // actually recognize at a glance.
        var func = _map?.FunctionForAddress(pc);
        string frameName = func is (string fname, int offset)
            ? (offset == 0 ? fname : $"{fname}+0x{offset:X}")
            : $"PC=${pc:X4}";

        dap.SendResponse(requestSeq, "stackTrace", new
        {
            stackFrames = new[]
            {
                new
                {
                    id = 0,
                    name = frameName,
                    line,
                    column = 1,
                    source = new { name = sourceName, path = sourcePath }
                }
            },
            totalFrames = 1
        });
    }

    private void Variables(DapServer dap, int requestSeq, JsonNode? args)
    {
        int reference = args?["variablesReference"]?.GetValue<int>() ?? 0;

        object[] vars = reference switch
        {
            1 => RegisterVariables(CapturedRegisters(dap)),
            2 => new object[] // Bus — live address/data/control monitor, your project's whole point
            {
                new { name = "Address bus", value = CurrentPc() is ushort pc ? $"${pc:X4}" : "????", variablesReference = 0 },
                // TODO: add a ReadBusState call to surface the data bus and
                // control lines (RWB, SYNC, PHI2, RDY...)
            },
            3 => GlobalVariables(), // named DATA/UDATA/KDATA symbols from the .map file
            _ => Array.Empty<object>()
        };

        dap.SendResponse(requestSeq, "variables", new { variables = vars });
    }

    private static object[] RegisterVariables(Registers regs) => new object[]
    {
        new { name = "A",  value = $"${regs.A:X2}",  variablesReference = 0 },
        new { name = "X",  value = $"${regs.X:X2}",  variablesReference = 0 },
        new { name = "Y",  value = $"${regs.Y:X2}",  variablesReference = 0 },
        new { name = "SP", value = $"${regs.SP:X2}", variablesReference = 0 },
        new { name = "PC", value = $"${regs.PC:X4}", variablesReference = 0 },
        new { name = "P",  value = $"${regs.Flags:X2}", variablesReference = 0 },
    };

    private object[] GlobalVariables()
    {
        if (_map is null) return Array.Empty<object>();

        // Best-effort single-byte read per symbol — symbols.dbg's "aux entries"
        // actually carry real type/size info (struct layouts, array lengths,
        // etc. — see the raw file); parsing those would let this show a
        // properly-sized/typed value instead of a raw byte. Worth doing once
        // the basic step/breakpoint loop is solid.
        return _map.DataSymbols.Select(sym =>
        {
            byte value;
            try { value = _serial.ReadMemory((ushort)sym.Address, 1)[0]; }
            catch { value = 0; }
            return (object)new { name = sym.Name, value = $"${value:X2}", variablesReference = 0 };
        }).ToArray();
    }

    private void ReadMemory(DapServer dap, int requestSeq, JsonNode? args)
    {
        var addrStr = args?["memoryReference"]?.GetValue<string>() ?? "0";
        int address = checked(Convert.ToInt32(addrStr.Replace("0x", "", StringComparison.OrdinalIgnoreCase), 16) +
            (args?["offset"]?.GetValue<int>() ?? 0));
        int count = args?["count"]?.GetValue<int>() ?? 16;
        if (address < 0 || address > 0xFFFF || count < 0 || (long)address + count > 0x10000)
            throw new ArgumentOutOfRangeException(nameof(args), "Invalid DAP memory range");
        var bytes = _serial.ReadMemory((ushort)address, count);
        dap.SendResponse(requestSeq, "readMemory", new
        {
            address = $"0x{address:X4}",
            data = Convert.ToBase64String(bytes)
        });
    }

    private void WriteMemory(DapServer dap, int requestSeq, JsonNode? args)
    {
        var addrStr = args?["memoryReference"]?.GetValue<string>() ?? "0";
        int address = checked(Convert.ToInt32(addrStr.Replace("0x", "", StringComparison.OrdinalIgnoreCase), 16) +
            (args?["offset"]?.GetValue<int>() ?? 0));
        var data = Convert.FromBase64String(args?["data"]?.GetValue<string>() ?? "");
        if (address < 0 || address > 0xFFFF || (long)address + data.Length > 0x10000)
            throw new ArgumentOutOfRangeException(nameof(args), "Invalid DAP memory range");
        _serial.WriteMemory((ushort)address, data);
        dap.SendResponse(requestSeq, "writeMemory", new { bytesWritten = data.Length });
    }
}
