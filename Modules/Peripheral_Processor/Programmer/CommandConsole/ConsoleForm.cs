using System.IO.Ports;

namespace PeripheralProgrammerConsole;

internal sealed partial class ConsoleForm : Form
{
    private sealed record CommandInfo(string Name, string Arguments, string Description, string Example);

    // Names and order mirror Peripheral_ProcessorV2/CommandList/CommandList.c.
    private static readonly CommandInfo[] Commands =
    [
        new("GETDEVICETYPE", "", "Returns the module name.", "GETDEVICETYPE"),
        new("GETVERSION", "", "Returns the firmware version.", "GETVERSION"),
        new("READMEMORY", "address count", "Reads 1–64 bytes; address and count are hexadecimal.", "READMEMORY 0234 10"),
        new("PAGEREGISTER", "page", "Sets the ROM page (hexadecimal 0–F).", "PAGEREGISTER 2"),
        new("STEP", "", "Single-steps the CPU.", "STEP"),
        new("CONTINUE", "", "Continues CPU execution.", "CONTINUE"),
        new("HALT", "", "Halts the CPU.", "HALT"),
        new("SETBREAK", "address | NONE", "Sets a hexadecimal CPU breakpoint or clears it.", "SETBREAK 8000  (or SETBREAK NONE)"),
        new("READREGISTER", "", "Captures and returns CPU registers.", "READREGISTER"),
        new("DEBUGSTATUS", "", "Returns RUN, BREAK, or HALT and the last address.", "DEBUGSTATUS"),
        new("WRITEBUFFER", "address byte [byte…]", "Writes up to 16 hexadecimal bytes.", "WRITEBUFFER 8000 A9 01 8D 00 02"),
        new("ERASESECTOR", "sector", "Erases one 4 KB flash sector in the CPU ROM window (hexadecimal 0–7).", "ERASESECTOR 0"),
        new("ERASEPART", "", "Erases the entire flash chip.", "ERASEPART"),
        new("CHIPID", "", "Reads the flash chip ID.", "CHIPID"),
        new("PARTTYPE", "", "Reads the flash manufacturer ID.", "PARTTYPE"),
        new("HOSTRESET", "", "Resets the CPU board.", "HOSTRESET"),
        new("PRGM", "", "Legacy command; firmware currently reports that memory commands should be used.", "PRGM"),
        new("CLOCKPULSES", "count", "Generates 1–255 clock pulses (hexadecimal).", "CLOCKPULSES 10"),
        new("READBYTE", "address", "Reads one byte at a hexadecimal address.", "READBYTE 0234"),
        new("WRITEBYTE", "address value", "Writes one byte; both values are hexadecimal.", "WRITEBYTE 0234 A5")
    ];

    private SerialPort? _port;
    private bool _pending;
    private int? _lastPage;

    public ConsoleForm()
    {
        InitializeComponent();

        _commands.Items.AddRange(Commands.Select(c => (object)c.Name).ToArray());
        _commands.SelectedIndex = 0;
        _commands.SelectedIndexChanged += (_, _) => UpdateHelp();
        _arguments.TextChanged += (_, _) => UpdateHelp();
        _connect.Click += (_, _) => ToggleConnection();
        _send.Click += async (_, _) => await SendCommandAsync();
        _resume.Click += (_, _) => { _pending = false; _resume.Enabled = false; Append("Resuming reply collection."); };
        _cancel.Click += (_, _) => Disconnect("Pending command cancelled; connection closed to discard any late reply.");
        _ports.DropDown += (_, _) => RefreshPorts();
        FormClosing += (_, _) => ClosePort();
        RefreshPorts();
        UpdateHelp();
    }

    private void RefreshPorts()
    {
        var selected = _ports.SelectedItem as string;
        _ports.Items.Clear();
        _ports.Items.AddRange(SerialPort.GetPortNames().OrderBy(x => x).Cast<object>().ToArray());
        if (selected is not null && _ports.Items.Contains(selected)) _ports.SelectedItem = selected;
        else if (_ports.Items.Count > 0) _ports.SelectedIndex = 0;
    }

    private void UpdateHelp()
    {
        var info = Commands.FirstOrDefault(c => c.Name == _commands.SelectedItem as string);
        if (info is null) return;
        _help.Text = GetCommandHelp(info);
        _arguments.Enabled = !string.IsNullOrEmpty(info.Arguments);
    }

    private string GetCommandHelp(CommandInfo info)
    {
        var entered = string.IsNullOrWhiteSpace(_arguments.Text) ? "(none)" : _arguments.Text.Trim();
        var expected = string.IsNullOrEmpty(info.Arguments) ? "No arguments" : $"Arguments: {info.Arguments} (hexadecimal)";
        UpdateBusPreview(info);
        return $"{expected}. {info.Description}{Environment.NewLine}Example: {info.Example}{Environment.NewLine}Entered: {entered}";
    }

    private void ToggleConnection()
    {
        if (_port?.IsOpen == true) { ClosePort(); Append("Disconnected."); return; }
        if (_ports.SelectedItem is not string name) { Append("Select a serial port first."); return; }
        try
        {
            _port = new SerialPort(name, 115200, Parity.None, 8, StopBits.One)
            { Handshake = Handshake.None, NewLine = "\n", ReadTimeout = 250, WriteTimeout = 2000 };
            _port.Open();
            _port.DiscardInBuffer();
            _connect.Text = "Disconnect";
            _ports.Enabled = false;
            Append($"Connected to {name} at 115200 8N1.");
        }
        catch (Exception ex) { ClosePort(); Append($"Connection failed: {ex.Message}"); }
    }

    private async Task SendCommandAsync()
    {
        var info = Commands.FirstOrDefault(c => c.Name == _commands.SelectedItem as string);
        if (_port?.IsOpen != true || info is null || _pending) return;
        var args = _arguments.Text.Trim();
        if (!ValidateArgs(info.Name, args, out var reason))
        {
            MessageBox.Show(this, $"{reason}{Environment.NewLine}{Environment.NewLine}{GetCommandHelp(info)}", "Invalid arguments", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }
        if (info.Name == "ERASEPART" && MessageBox.Show(this, "ERASEPART erases the entire flash chip. Continue?", "Confirm full chip erase", MessageBoxButtons.YesNo, MessageBoxIcon.Warning) != DialogResult.Yes) return;

        var command = string.IsNullOrEmpty(args) ? info.Name : $"{info.Name} {args}";
        var port = _port;
        try
        {
            if (info.Name == "PAGEREGISTER" && TryHex(args, out var pageValue))
                _lastPage = (int)pageValue;
            UpdateBusPreview(info);
            _pending = true;
            SetWaitingUi(true);
            Append($"> {command}");
            port.DiscardInBuffer();
            foreach (var value in System.Text.Encoding.ASCII.GetBytes(command + "\n"))
            {
                port.Write([value], 0, 1);
                await Task.Delay(2); // Match the peripheral programmer's established byte pacing.
            }
            if (_pause.Checked)
            {
                Append("Command sent. Process the breakpoint in the debugger, then choose Resume reply wait.");
                while (_pending && port.IsOpen) await Task.Delay(100);
                if (!port.IsOpen) return;
            }
            var response = await ReadLineAsync(port, TimeSpan.FromMinutes(10));
            Append($"< {(string.IsNullOrEmpty(response) ? "(empty reply)" : response)}");
            if (info.Name is "READBYTE" or "READMEMORY") UpdateDataPreview(response);
        }
        catch (TimeoutException)
        {
            Append("Timed out waiting for the programmer reply; disconnecting to clear the pending transaction.");
            ClosePort();
        }
        catch (Exception ex) { Append($"Serial error: {ex.Message}"); }
        finally
        {
            if (_pending) _pending = false;
            SetWaitingUi(false);
        }
    }

    private static async Task<string> ReadLineAsync(SerialPort port, TimeSpan timeout)
    {
        var response = new System.Text.StringBuilder();
        var until = DateTime.UtcNow + timeout;
        while (DateTime.UtcNow < until)
        {
            if (!port.IsOpen) throw new IOException("Serial port was closed.");
            var chunk = port.ReadExisting();
            foreach (var ch in chunk)
            {
                if (ch == '\n') return response.ToString().TrimEnd('\r');
                response.Append(ch);
            }
            await Task.Delay(20);
        }
        throw new TimeoutException();
    }

    private static bool ValidateArgs(string command, string args, out string reason)
    {
        reason = "";
        var parts = args.Split(' ', StringSplitOptions.RemoveEmptyEntries);
        bool Hex(string s, uint max = 0xFFFF) => uint.TryParse(s, System.Globalization.NumberStyles.HexNumber, null, out var v) && v <= max;
        bool count(int min, int max) => parts.Length >= min && parts.Length <= max;
        bool valid = command switch
        {
            "READMEMORY" => count(2, 2) && Hex(parts[0]) && Hex(parts[1], 64) && Hex(parts[1], 0xFFFF) && Convert.ToUInt32(parts[1], 16) > 0 && Convert.ToUInt32(parts[0], 16) + Convert.ToUInt32(parts[1], 16) <= 0x10000,
            "PAGEREGISTER" => count(1, 1) && Hex(parts[0], 15),
            "ERASESECTOR" => count(1, 1) && Hex(parts[0], 7),
            "SETBREAK" => count(1, 1) && (parts[0].Equals("NONE", StringComparison.OrdinalIgnoreCase) || Hex(parts[0])),
            "WRITEBUFFER" => count(2, 17) && Hex(parts[0]) && parts.Skip(1).All(x => Hex(x, 0xFF)) && Convert.ToUInt32(parts[0], 16) + parts.Length - 1 <= 0x10000,
            "CLOCKPULSES" => count(1, 1) && Hex(parts[0], 255) && Hex(parts[0], 0xFFFF) && Convert.ToUInt32(parts[0], 16) > 0,
            "READBYTE" => count(1, 1) && Hex(parts[0]),
            "WRITEBYTE" => count(2, 2) && Hex(parts[0]) && Hex(parts[1], 0xFF),
            "GETDEVICETYPE" or "GETVERSION" or "STEP" or "CONTINUE" or "HALT" or "READREGISTER" or "DEBUGSTATUS" or "ERASEPART" or "CHIPID" or "PARTTYPE" or "HOSTRESET" or "PRGM" => parts.Length == 0,
            _ => false
        };
        if (!valid) reason = $"Arguments are invalid for {command}. Use hexadecimal values as shown in the command help.";
        return valid;
    }

    private void SetWaitingUi(bool waiting)
    {
        _send.Enabled = !waiting;
        _commands.Enabled = !waiting;
        var info = Commands.FirstOrDefault(c => c.Name == _commands.SelectedItem as string);
        _arguments.Enabled = !waiting && info is not null && !string.IsNullOrEmpty(info.Arguments);
        _pause.Enabled = !waiting;
        _resume.Enabled = waiting && _pause.Checked;
        _cancel.Enabled = waiting;
    }

    private void UpdateBusPreview(CommandInfo info)
    {
        var args = _arguments.Text.Split(' ', StringSplitOptions.RemoveEmptyEntries);
        int? page = _lastPage;
        int? address = null;
        int? data = null;

        if (info.Name == "PAGEREGISTER")
            page = args.Length > 0 && TryHex(args[0], out var pageValue) ? (int)pageValue : null;

        if (info.Name is "READMEMORY" or "READBYTE" or "WRITEBUFFER" or "WRITEBYTE")
            address = args.Length > 0 && TryHex(args[0], out var addressValue) ? (int)addressValue : null;

        if (info.Name == "WRITEBYTE")
            data = args.Length > 1 && TryHex(args[1], out var byteValue) && byteValue <= 0xFF ? (int)byteValue : null;
        else if (info.Name == "WRITEBUFFER")
            data = args.Length > 1 && TryHex(args[1], out var bufferByte) && bufferByte <= 0xFF ? (int)bufferByte : null;

        SetBitIndicators(_pageRadios, page);
        SetBitIndicators(_addressRadios, address);
        SetBitIndicators(_dataRadios, data);
    }

    private void UpdateDataPreview(string response)
    {
        var first = response.Split(' ', StringSplitOptions.RemoveEmptyEntries).FirstOrDefault();
        int? value = first is not null && TryHex(first, out var parsed) && parsed <= 0xFF ? (int)parsed : null;
        SetBitIndicators(_dataRadios, value);
    }

    private static bool TryHex(string text, out uint value) =>
        uint.TryParse(text, System.Globalization.NumberStyles.HexNumber, null, out value);

    private static void SetBitIndicators(RadioButton[] bits, int? value, int bitOffset = 0)
    {
        for (var i = 0; i < bits.Length; i++)
        {
            var bit = bitOffset + bits.Length - 1 - i;
            bits[i].Checked = value.HasValue && ((value.Value >> bit) & 1) != 0;
        }
    }

    private void Append(string text)
    {
        if (InvokeRequired) { BeginInvoke(() => Append(text)); return; }
        _log.AppendText($"{DateTime.Now:HH:mm:ss} {text}{Environment.NewLine}");
    }

    private void Disconnect(string message) { ClosePort(); Append(message); }
    private void ClosePort()
    {
        _pending = false;
        try { if (_port?.IsOpen == true) _port.Close(); } catch { }
        _port?.Dispose();
        _port = null;
        _connect.Text = "Connect";
        _ports.Enabled = true;
        SetWaitingUi(false);
    }
}
