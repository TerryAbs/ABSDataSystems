# Peripheral Programmer Command Console

Designer-based Windows Forms serial console for the command table in `Peripheral_ProcessorV2/CommandList/CommandList.c`. Its standard form layout places the command list on the left, command arguments and helper text at the upper right, and command replies in the results window below.

The bottom bus preview shows the selected command's page bits (P3–P0), all address bits (A15–A0), and data bits (D7–D0) in one horizontal row per group. Each bit has an unlabeled radio indicator beneath its bit name: filled means high/true and blank means low/false. It updates as arguments are entered. `WRITEBYTE` and `WRITEBUFFER` show the first byte to write; `READBYTE` and `READMEMORY` show the first returned byte after the reply arrives. The form opens wide enough to display the full bus preview at once.

## Run

Open `PeripheralProgrammerConsole.csproj` in Visual Studio or build it with the .NET 9 SDK. Select the Peripheral Processor COM port and connect. The console uses 115200 baud, 8 data bits, no parity, and one stop bit. Commands are terminated with LF, and outgoing bytes are paced by 2 ms to match the existing programmer utility.

Choose a command, enter its arguments when shown, and press **Send**. Numeric command arguments use hexadecimal, matching the firmware parser. The console displays the command and its one-line reply. It checks argument counts and ranges before sending. `ERASEPART` asks for confirmation because it erases the entire flash chip.

To stop at a breakpoint in the Peripheral Processor firmware debugger, enable the breakpoint wait option before sending. The console sends the command and holds off collecting its reply. Process the breakpoint in the debugger, then click **Resume reply wait** to collect the buffered response. Only one command can be pending at a time. If a reply times out, the console disconnects so a late response cannot be mistaken for the next command.

## Command catalog

The selectable list mirrors the V2 firmware command table. `PRGM` remains selectable because firmware lists it; the current handler responds `FAIL Use memory commands`.
