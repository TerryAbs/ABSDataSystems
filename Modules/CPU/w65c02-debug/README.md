# W65C02 Hardware Debugger

Two projects that together let VS Code's debug UI drive your real W65C02
board over serial:

```
vscode-extension/   TypeScript, packages + declares the "w65c02" debug type
debug-adapter/       C#, the actual DAP <-> serial translator VS Code spawns
```

The adapter uses the Peripheral Processor V2 ASCII command protocol described
in `../../Peripheral_Processor/Peripheral_ProcessorV2/DEBUG_PROTOCOL.md`.
On the connected V2 peripheral board, ROM programming and full read-back,
reset, step, breakpoint, and DAP continue/pause have been verified, including
through VS Code (attach configuration, `debugServer: 4711`). NMI register
capture works since CPU CPLD Rev 09, which qualifies CPU RAM writes with PHI2
(the earlier "unreliable RAM" was back-to-back CPU writes corrupting the
stack).

The stack trace and source location use the opcode address from
`DEBUGSTATUS`, which does not disturb the CPU. The Registers scope is marked
expensive and captured on demand once per stop: the NMI monitor executes the
instruction at the stopped PC (a 65C02 takes NMI only after the current
instruction), so the adapter refreshes the stack view and notes the new PC in
the Debug Console.

The debug adapter is bundled in the extension (since 0.0.2), so selecting the
plain launch configuration and pressing F5 starts it. To debug the adapter
itself, run `W65C02DebugAdapter.exe --server 4711` and use the attach
configuration (the server accepts one session and then exits), or set
`adapterPath` in the launch configuration to use a different build.

## How it fits together

- When you hit "Start Debugging" on a `w65c02` configuration, the extension
  starts its bundled C# adapter and VS Code talks to it over stdin/stdout — no
  sockets.
- `DapServer.cs` is the wire protocol only: Content-Length framed JSON in
  and out. It knows nothing about the W65C02.
- `W65C02DebugSession.cs` is where DAP requests (`launch`, `next`,
  `continue`, `setBreakpoints`, `variables`, `readMemory`, ...) get
  translated into calls on `SerialLink`.
- `SerialLink.cs` sends the programmer-board commands, validates responses,
  programs and verifies S19 ROM images, and captures registers through the NMI monitor.
  WDC S19 RAM data records are skipped when programming ROM; BIOS startup copies
  initialized data into RAM after reset.
  Programming erases the eight sectors in the CPU's $8000-$FFFF ROM window.
- `SymbolTable.cs` reads the WDC `.dbg` file for address to source mapping.

## Build

**Extension:**
```
cd vscode-extension
npm install
npm run compile
```
To package it with a fresh copy of the adapter (needs the .NET 8 SDK) and
install it:
```
npm run package
code --install-extension w65c02-debug-0.0.2.vsix --force
```
Then run "Developer: Reload Window" in VS Code. Repeat after changing the
adapter, otherwise F5 keeps using the old bundled copy.

**Debug adapter:**
```
cd debug-adapter
dotnet build
```
The bundled adapter is built for win-x64; change the `bundle-adapter` script
in `vscode-extension/package.json` for another platform.

## What to wire up first

1. **Hardware validation** — flash matching V2 processor and CPU BIOS builds,
   then exercise reset, read, step, breakpoint, pause, and ROM programming on
   the physical boards. There is one hardware breakpoint comparator; extra
   breakpoints are reported as unverified.
2. **Bus visibility** — the "Bus" scope in `Variables()` currently only
   shows the address bus (reusing `Registers.PC`). Extend `ReadRegisters`
   (or add a separate `ReadBusState()` call) to also expose the data bus
   and control lines (RWB, SYNC, PHI2, RDY, IRQB...) as their own
   variables — this is the part that makes the debugger actually reflect
   what your monitor board sees, beyond a normal software debugger.

## Extending beyond stock DAP

Standard DAP gives you breakpoints, step, registers, and memory for free.
For real-time waveform-style views of the address/data/control lines
during free-run, standard DAP variables won't update live — you'd want a
custom VS Code **webview panel** in the extension, fed by custom DAP
events (`dap.SendEvent("busUpdate", new { ... })`) that the extension
listens for and renders. That's a good phase-two addition once the core
step/breakpoint/register loop is solid.
