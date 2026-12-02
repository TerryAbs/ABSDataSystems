# Change Log

All notable changes to the files published in this repository.

---

## 2026-12-02 — 6502 system firmware, CPU Board V1.3, hardware updates

### New: 6502 system firmware and tools (`Modules/`)

The `Modules/` folder mirrors the development `Firmware/` folder, so the
relative `../Library` include paths used by these projects resolve against
`Modules/Library`.

| Path | What it is | Toolchain |
| --- | --- | --- |
| `Modules/CPU/CPU_Board_BIOS_VS/` | W65C02 CPU board BIOS (C + assembly), VS Code project | CMake + Ninja driving the WDC 65C02 compiler/assembler/linker |
| `Modules/CPU/CPU_Board_BIOS/` | Same BIOS, original WDC Makefile build | WDC tools + `make` |
| `Modules/CPU/ATF1502_V2/` | **Released** ATF1502 CPU glue-logic CPLD, Revision 09 (11/21/2026). Includes the `.jed` programming file | WinCUPL |
| `Modules/CPU/ATF1502_V1/` | Earlier ATF1502 CPLD design (Revision 01), kept for reference | WinCUPL |
| `Modules/CPU/Page_Controller/`, `Page_Controller_V2/` | AVR ROM page register and system reset controller, plus tester | Microchip Studio |
| `Modules/CPU/Peripherial_Select_Controller/` | AVR peripheral chip-select controller (PSC), plus tester | Microchip Studio |
| `Modules/CPU/Interrupt_Controller/` | AVR interrupt controller, plus IRQ tester | Microchip Studio |
| `Modules/CPU/Z80_DMA_Controller/` | AVR Z80/DMA bus controller, plus tester | Microchip Studio |
| `Modules/CPU/w65c02-debug/` | VS Code hardware debugger for the W65C02 board: C# Debug Adapter Protocol server + VS Code extension (`.vsix` 0.0.2 included) | .NET 8, Node/TypeScript |
| `Modules/CPU/MakeTestPattern/` | Windows tool that generates CPLD test patterns | .NET 8 WinForms |
| `Modules/Peripheral_Processor/Peripheral_ProcessorV2/` | Peripheral Processor V2 firmware: ROM programmer, single-step/breakpoint debugger, CPU clock control. Protocol in `DEBUG_PROTOCOL.md` | Microchip Studio |
| `Modules/Peripheral_Processor/Programmer/` | Windows ROM programmer (S19) and a command console for the Peripheral Processor | .NET WinForms |
| `Modules/Win_Comm_App/` | Vintage Computer Tester host application, serial/error-handler class libraries, and board test scripts | .NET WinForms |
| `Modules/TLA_6502_Decoder/` | Decodes Tektronix logic-analyzer captures into 6502 instruction listings | .NET WinForms |

Highlights of the firmware at this release:

* CPU CPLD Rev 06–09: JLink_Mode gates memory and I/O, PGREN implemented,
  JLink_Mode enables every chip select during programmer access, and CPU write
  cycles are qualified with PHI2 (fixes RAM/stack corruption seen during NMI
  register capture).
* Peripheral Processor V2: bus handling corrected against the schematic,
  longer JLink_Mode strobe for CPU board I/O accesses, ValidateHardware
  disabled at startup.
* w65c02-debug: program counter taken from `DEBUGSTATUS` (does not disturb the
  CPU), registers captured on demand, debug adapter bundled in the extension.
* CPU_Board_BIOS_VS: fixed VS Code launch ROM file and build task.

### New: CPU Board V1.3 (`Altium/ProjectFiles/CPU_Board_V1_3/`)

* New hardware revision of the 6502 CPU main board. This is now the current
  CPU board design.
* Fixes missing pin connections on IC1 found during bring-up, and renames the
  Program_ROM_RAM signals to CPU signal names.
* `CPU_Board_V1_2/` is kept because boards have been built from it.

### Updated: Digital Output Card → V1.2 (`Altium/ProjectFiles/Digital_Output_Card/`)

* Folder now holds the V1.2 project (`Digital_Output_Card_V1_2.PrjPcb`) with
  fresh Gerber, NC drill and BOM outputs in `Project Outputs for Digital_Output_Card_V1_2/`.
* Corrects two terms on the second shift register.
* V1.1 project file and outputs were removed from this folder.

### Updated: other boards

| Board | Change |
| --- | --- |
| CPU Board V1.2 | Schematic updates (CPU, peripheral bus, programmer interface; pull-up resistor; notes on unconnected pins); regenerated PDF/DRC; BOM output added |
| Digital Input Card V1.1 | Minor schematic changes; BOM output added |
| Display Card V1.1 | Minor schematic changes; schematic PDF, OutJob and BOM output added |
| IO_Combo V1.2 | SD and USB chip-select lines un-swapped; WiFi schematic symbol orientation fixed; PCB updated; DRC regenerated; BOM output added |
| Peripheral Processor Board V2 | Schematic signal renames (Program_ROM_RAM → CPU) and LED monitor updates; PCB updated; PDF/DRC regenerated; BOM output added |
| Relay Card V1.1, SD Card | Project file updates |

### Other

* `Altium/ProjectFiles/MPC.DsnWrk`: added CPU_Board_V1_3 and pointed the
  Digital Output Card entry at V1.2.
* New `CHANGELOG.md` (this file) and a rewritten `README.md`.
* Credentials found in two development files were replaced with placeholders
  in the published copies: `Modules/Win_Comm_App/cls_Error_Handler/Error_Handler.cs`
  (SMTP settings) and `Modules/Win_Comm_App/Test_Scripts/WiFi_Test_Script.script`
  (WiFi SSID/password). Fill in your own values before using them.

---

## Earlier releases

| Date | Change |
| --- | --- |
| 2026-03-02 | AVR64DD32 demo moved to its own repository |
| 2026-03-01 | AVR64DD32 complete demo project |
| 2026-02-14 | Microchip tool demo code (Microchip Studio, MPLAB X, VS Code) |
| 2025-11-22 | Sample Doxygen configuration; shared library and DAC module from the "RandomThought_1" video; part datasheet collection |
| 2025-10-07 | Altium hardware files and part libraries; initial commit |
