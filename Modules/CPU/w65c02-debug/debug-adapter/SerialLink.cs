using System.IO.Ports;

namespace W65C02DebugAdapter;

public sealed record Registers(byte A, byte X, byte Y, byte SP, ushort PC, byte Flags);
public sealed record DebugStatus(string State, ushort? Address);

public sealed class SerialLink : IDisposable
{
    private const int MaxDataSize = 64;
    private readonly object _gate = new();
    private readonly Func<string, string>? _exchange;
    private SerialPort? _port;
    private bool _desynchronized;
    private bool _cpuRunning;

    public SerialLink() { }
    internal SerialLink(Func<string, string> exchange) => _exchange = exchange;

    public void Connect(string portName, int baudRate)
    {
        lock (_gate)
        {
            _port = new SerialPort(portName, baudRate) { NewLine = "\n", ReadTimeout = 3000, WriteTimeout = 3000 };
            try
            {
                _port.Open();
                string device = SendCommand("GETDEVICETYPE");
                string version = SendCommand("GETVERSION");
                if (!device.Equals("Programmer", StringComparison.OrdinalIgnoreCase))
                    throw new IOException($"Unexpected device: {device}");
                Console.Error.WriteLine($"Connected: {device} / {version}");
                _port.ReadTimeout = 60000;
                _port.WriteTimeout = 60000;
            }
            catch { _port.Dispose(); _port = null; throw; }
        }
    }

    public void Reset() { SendCommand("HOSTRESET"); _cpuRunning = false; }
    public void SingleStep() => SendCommand("STEP");
    public void Continue() { SendCommand("CONTINUE"); _cpuRunning = true; }
    public void Halt() { SendCommand("HALT"); _cpuRunning = false; }
    public void SetBreakpointAddress(ushort? address) =>
        SendCommand(address is ushort value ? $"SETBREAK {value:X4}" : "SETBREAK NONE");

    public DebugStatus GetDebugStatus()
    {
        var parts = SendCommand("DEBUGSTATUS").Split(' ', StringSplitOptions.RemoveEmptyEntries);
        if (parts.Length != 2 || (parts[0] != "RUN" && parts[0] != "HALT" && parts[0] != "BREAK"))
            throw new IOException("Invalid DEBUGSTATUS response");
        ushort? address = parts[1] == "????" ? null : Convert.ToUInt16(parts[1], 16);
        if (parts[0] != "RUN") _cpuRunning = false;
        return new DebugStatus(parts[0], address);
    }

    public Registers ReadRegisters()
    {
        var values = ParseHexBytes(SendCommand("READREGISTER"));
        if (values.Length != 5) throw new IOException("READREGISTER must return five bytes");
        byte sp = values[3];
        try
        {
            byte flags = ReadByte((ushort)(0x100 + (byte)(sp + 1)));
            byte pcl = ReadByte((ushort)(0x100 + (byte)(sp + 2)));
            byte pch = ReadByte((ushort)(0x100 + (byte)(sp + 3)));
            return new Registers(values[0], values[1], values[2], (byte)(sp + 3), (ushort)(pcl | pch << 8), flags);
        }
        finally { WriteByte(0x00F4, 1); }
    }

    public byte[] ReadMemory(ushort address, int length)
    {
        ValidateRange(address, length);
        var result = new byte[length];
        for (int offset = 0; offset < length; offset += MaxDataSize)
        {
            int count = Math.Min(MaxDataSize, length - offset);
            var bytes = ParseHexBytes(SendCommand($"READMEMORY {address + offset:X4} {count:X4}"));
            if (bytes.Length != count) throw new IOException($"READMEMORY returned {bytes.Length} bytes, expected {count}");
            Array.Copy(bytes, 0, result, offset, count);
        }
        return result;
    }

    public void WriteMemory(ushort address, byte[] data)
    {
        ArgumentNullException.ThrowIfNull(data);
        ValidateRange(address, data.Length);
        if (data.Length == 0) return;
        if (address < 0x0200 || address + data.Length > 0x7F00)
            throw new ArgumentException("DAP writes must stay within ordinary RAM ($0200-$7EFF)");
        WriteChunks(address, data);
    }

    private void WriteChunks(ushort address, byte[] data)
    {
        const int writeChunkSize = 16;
        for (int offset = 0; offset < data.Length; offset += writeChunkSize)
        {
            int count = Math.Min(writeChunkSize, data.Length - offset);
            string bytes = string.Join(' ', data.Skip(offset).Take(count).Select(b => b.ToString("X2")));
            SendCommand($"WRITEBUFFER {address + offset:X4} {bytes}");
        }
    }

    public void ProgramRom(string s19Text, Action<string>? onProgress = null)
    {
        var records = ParseS19(s19Text);
        if (records.Count == 0) throw new FormatException("No S1 ROM data records");
        var expected = new HashSet<int>();
        var romRecords = new List<(ushort Address, byte[] Data)>();
        foreach (var (address, data) in records)
        {
            // WDC's S19 also contains DATA's RAM address. Startup copies its
            // initialized value from ROM, so that record is not flashed.
            if (address >= 0x0200 && address + data.Length <= 0x7F00) continue;
            if (address < 0x8000 || address + data.Length > 0x10000)
                throw new FormatException("S19 data must stay within RAM data or ROM");
            romRecords.Add((address, data));
            for (int i = 0; i < data.Length; i++)
                if (!expected.Add(address + i)) throw new FormatException($"Overlapping S19 data at ${address + i:X4}");
        }
        if (romRecords.Count == 0) throw new FormatException("No ROM data records");
        // Firmware maps sectors 0..7 to the CPU's $8000-$FFFF ROM window.
        // ERASEPART would erase the entire SST39SF040, including other pages.
        for (int sector = 0; sector < 8; sector++)
            SendCommand($"ERASESECTOR {sector:X1}");
        SendCommand("PAGEREGISTER 0");
        onProgress?.Invoke($"Erased CPU ROM window. Programming {expected.Count} bytes...");
        foreach (var (address, data) in romRecords)
        {
            WriteChunks(address, data);
            if (!ReadMemory(address, data.Length).SequenceEqual(data))
                throw new IOException($"ROM verification failed at ${address:X4}");
        }
        onProgress?.Invoke($"Programming complete: {expected.Count} bytes verified.");
    }

    private static List<(ushort Address, byte[] Data)> ParseS19(string text)
    {
        var records = new List<(ushort, byte[])>();
        foreach (var raw in text.Split('\n'))
        {
            string line = raw.Trim();
            if (line.Length == 0) continue;
            if (line.Length < 4 || line[0] != 'S') throw new FormatException("Invalid S-record");
            if (line[1] != '1')
            {
                if ("059".Contains(line[1])) continue;
                throw new FormatException("Only 16-bit S1 data records are supported");
            }
            if (line.Length % 2 != 0) throw new FormatException("Odd-length S1 record");
            byte[] bytes;
            try { bytes = Convert.FromHexString(line[2..]); }
            catch (FormatException ex) { throw new FormatException("Invalid S1 hex data", ex); }
            if (bytes.Length < 4 || bytes[0] != bytes.Length - 1 || bytes.Sum(b => (int)b) % 256 != 255)
                throw new FormatException("Invalid S1 length or checksum");
            var data = bytes[3..^1];
            if (data.Length > 0) records.Add(((ushort)(bytes[1] << 8 | bytes[2]), data));
        }
        return records;
    }

    private static void ValidateRange(ushort address, int length)
    {
        if (length < 0 || (long)address + length > 0x10000)
            throw new ArgumentOutOfRangeException(nameof(length), "Memory range exceeds 16-bit address space");
    }

    private byte ReadByte(ushort address)
    {
        var bytes = ParseHexBytes(SendCommand($"READBYTE {address:X4}"));
        if (bytes.Length != 1) throw new IOException("READBYTE must return one byte");
        return bytes[0];
    }
    private void WriteByte(ushort address, byte value) => SendCommand($"WRITEBYTE {address:X4} {value:X2}");

    private static byte[] ParseHexBytes(string line)
    {
        try { return line.Split(' ', StringSplitOptions.RemoveEmptyEntries).Select(s => Convert.ToByte(s, 16)).ToArray(); }
        catch (Exception ex) when (ex is FormatException or OverflowException)
        { throw new IOException("Invalid hex response", ex); }
    }

    private string SendCommand(string command)
    {
        lock (_gate)
        {
            if (_desynchronized) throw new IOException("Serial link lost synchronization; reconnect before retrying");
            if (_port is null && _exchange is null) throw new InvalidOperationException("Not connected");
            string line;
            try
            {
                if (_exchange is not null) line = _exchange(command);
                else
                {
                    if (_cpuRunning)
                    {
                        // The current AVR command monitor drops back-to-back
                        // UART bytes while it is clocking the CPU.
                        foreach (char character in command + "\n")
                        {
                            _port!.Write(character.ToString());
                            Thread.Sleep(3);
                        }
                    }
                    else _port!.WriteLine(command);
                    line = _port!.ReadLine();
                }
            }
            catch (Exception ex) when (ex is TimeoutException or IOException or InvalidOperationException)
            { _desynchronized = true; throw new IOException($"Serial transaction failed for {command}", ex); }
            line = line.TrimEnd('\r', '\n');
            if (line.StartsWith("FAIL", StringComparison.OrdinalIgnoreCase) || line.StartsWith("Failed", StringComparison.OrdinalIgnoreCase))
                throw new IOException($"Command '{command}' failed: {line}");
            return line;
        }
    }

    public void Dispose() => _port?.Dispose();
}
