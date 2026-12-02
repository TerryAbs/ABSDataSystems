# ABSDataSystems — The 6502 Project

Shared hardware designs, firmware and tools from the ABS Data Systems YouTube
channel, centred on **The 6502 Project**: a multiple-processor computer built
around a W65C02S CPU board and a family of AVR-based I/O cards on a common
peripheral bus.

See [CHANGELOG.md](CHANGELOG.md) for what changed in each release.

---

## System overview

* **CPU board**: W65C02S CPU, RAM in the lower address space, SST39SF040
  flash ROM in the upper address space (`$8000`–`$FFFF` window, paged), and an
  ATF1502 CPLD for address decoding and peripheral chip selects. AVR
  co-controllers provide the ROM page register/reset sequencing, peripheral
  select, interrupt controller and Z80/DMA bus control.
* **Peripheral Processor board**: an AVR board that programs the CPU board's
  ROM, single-steps the W65C02, sets a hardware breakpoint and captures
  registers. A VS Code debugger extension talks to it over serial.
* **I/O cards**: ADC, DAC, digital input, digital output, relay, display,
  keyboard/mouse, SD card, sound, FTDI USB serial, WiFi, and an IO_Combo card
  that combines several of these. Each card has its own AVR controller.

---

## Repository layout

```
Altium/
  Altium_Libraries/     Shared schematic/PCB part libraries, DRC rules, memory map, Gerber how-to
  ProjectFiles/         One folder per board (current revision), plus MPC.DsnWrk workspace
Modules/                Firmware and host tools (mirrors the development Firmware/ folder)
  Library/              Shared AVR driver library (CPU interface, delay, I2C, SPI, RTC, fonts, ...)
  DAC/                  DAC card firmware (Random Thoughts 1 video)
  CPU/                  W65C02 CPU board: BIOS, CPLD logic, AVR co-controllers, debugger
  Peripheral_Processor/ Peripheral Processor V2 firmware and Windows programmer
  Win_Comm_App/         Vintage Computer Tester host application and board test scripts
  TLA_6502_Decoder/     Logic-analyzer capture to 6502 listing decoder
  Doxyfile_Config       Sample Doxygen configuration
Microchip_Tool_Demo/    Same ADC/USART demo in Microchip Studio, MPLAB X and VS Code
AVR64DD32/ADC/          AVR64DD32 ADC example
Parts_PDF/              Datasheets for parts used in the project
```

The AVR64DD32 complete demo project lives in its own repository.

### Hardware (`Altium/ProjectFiles/`)

Each board folder holds the Altium project, schematics, PCB and a
`Project Outputs for …` folder with schematic PDF, DRC report, BOM and, where
generated, Gerber and NC drill files.

| Board | Folder | Revision |
| --- | --- | --- |
| 6502 CPU main board | `CPU_Board_V1_3` | **V1.3 (current)** |
| 6502 CPU main board | `CPU_Board_V1_2` | V1.2 (previous; boards exist) |
| Peripheral Processor | `Peripheral_Processor_Board_V2` | V2 |
| ADC I/O card | `ADC_IO_Card` | Original |
| DAC I/O card | `DAC_IO_Card` | Original |
| Digital input card | `Digital_Input_Card` | V1.1 |
| Digital output card | `Digital_Output_Card` | V1.2 |
| Display card | `Display_Card` | V1.1 |
| FTDI USB serial card | `FTDI_USB_Card` | V1.1 |
| IO_Combo card | `IO_Combo` | V1.2 |
| Keyboard / mouse card | `Keyboard_Mouse_Card` | Original |
| Relay card | `RelayCard` | V1.1 |
| SD card | `SD_Card` | Original |
| Sound card | `Sound_Card` | Original |
| WiFi card | `WiFi_Card` | V1.1 |

Open `Altium/ProjectFiles/MPC.DsnWrk` in Altium Designer to load every board
together with the part libraries.

### CPU board firmware (`Modules/CPU/`)

| Folder | Description |
| --- | --- |
| `CPU_Board_BIOS_VS/` | W65C02 BIOS in C and assembly. CMake + Ninja drive the WDC 65C02 tools; open in VS Code and press Ctrl+Shift+B to build `bios.bin` and `bios.S19`. |
| `CPU_Board_BIOS/` | The same BIOS with the original WDC Makefile build (run `make` in the folder). |
| `ATF1502_V2/` | **Released** CPU glue-logic CPLD (ATF1502, PLCC44), Revision 09. `ATF1502_PLCC_V2.pld` is the source; `.jed` is the programming file. |
| `ATF1502_V1/` | Earlier CPLD design, kept for reference. |
| `Page_Controller_V2/` | AVR ROM page register and three-stage system reset controller (current). `Page_Controller/` is the earlier version. |
| `Peripherial_Select_Controller/` | AVR peripheral chip-select controller, with tester project. |
| `Interrupt_Controller/` | AVR interrupt controller that reports which device raised IRQB, with tester project. |
| `Z80_DMA_Controller/` | AVR Z80 / DMA bus controller, with tester project. |
| `w65c02-debug/` | Hardware debugger: VS Code extension + C# Debug Adapter. Supports ROM programming, reset, step, one hardware breakpoint, continue/pause and register view. See its `README.md`. |
| `MakeTestPattern/` | Windows tool that generates CPLD test patterns. |

### Peripheral Processor (`Modules/Peripheral_Processor/`)

* `Peripheral_ProcessorV2/`: firmware for the Peripheral Processor V2 board.
  It programs the CPU board's flash ROM, drives the CPU clock (debug, 100 kHz,
  or the CPU board's own clock), and provides the single-step/breakpoint
  debugger. The ASCII serial command set is documented in `DEBUG_PROTOCOL.md`.
* `Programmer/`: Windows S19 ROM programmer and a command console for sending
  commands to the board by hand.

---

## Toolchains

Projects use different tools. Use the one that belongs to each project.

| Project type | Tool |
| --- | --- |
| Altium boards | Altium Designer |
| W65C02 BIOS | WDC 65C02 C compiler, assembler and linker; plus CMake and Ninja for `CPU_Board_BIOS_VS` |
| ATF1502 CPLD | Microchip (Atmel) WinCUPL; ATMISP programming-chain (`.chn`) files to program the part |
| AVR firmware (`.atsln` / `.cproj`) | Microchip Studio 7 (AVR-GCC) |
| MPLAB projects (`.X`) | MPLAB X IDE |
| Windows tools (`.sln` / `.csproj`) | Visual Studio with .NET |
| VS Code extension | Node.js / npm, VS Code |

The AVR projects include shared code from `Modules/Library` by relative path.
Keep the folder structure intact when you download or clone.

---

## Notes

* Placeholders such as `YOUR_WIFI_SSID` and `YOUR_SMTP_PASSWORD` mark
  settings you must fill in yourself.
* **Serial COM ports:** the VS Code debug configurations use the COM port of
  the Peripheral Processor board on the author's PC. Change `"port"` to the
  port your board shows up as (Windows Device Manager → Ports, or
  `/dev/ttyUSB0` on Linux) in:
  * `Modules/CPU/CPU_Board_BIOS_VS/.vscode/launch.json` (set to `COM7`, two places)
  * your own `launch.json` when you add a configuration from the
    w65c02-debug extension (its sample configurations default to `COM5`)
* Some firmware is still under active development; check the change log for
  the state of each part.

## License

MIT. See [LICENSE](LICENSE).
