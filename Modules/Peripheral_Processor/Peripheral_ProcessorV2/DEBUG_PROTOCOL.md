# V2 CPU debugger commands

Commands and responses are ASCII lines terminated by LF. Numeric arguments are hexadecimal. An empty response line means success; errors start with `FAIL`.

The firmware keeps PHI2 low while halted. `PGM_MODE` and `JLINK_MODE` stay high when the CPU owns the bus. Memory commands temporarily disable the CPU bus, access memory, then restore CPU ownership without advancing PHI2.

| Command | Response | Action |
| --- | --- | --- |
| `HOSTRESET` | empty line | Reset the CPU and clear debug state. |
| `STEP` | empty line | Clock through one instruction and stop at the next SYNC opcode fetch boundary. |
| `CONTINUE` | empty line | Start clocking in the main loop. The response means execution started. |
| `HALT` | empty line | Stop clocking after the current cycle. |
| `SETBREAK AAAA` | empty line | Stop when SYNC presents address `AAAA`. One breakpoint is supported. |
| `SETBREAK NONE` | empty line | Disable the breakpoint. |
| `DEBUGSTATUS` | `RUN AAAA`, `HALT AAAA`, or `BREAK AAAA` | Report clock state and the last SYNC address. `????` means none observed yet. Poll after `CONTINUE` to detect a breakpoint. |
| `CLOCKPULSES NN` | empty line | Generate 1 to 255 cycles while halted. |
| `CLOCKMODE DEBUG` | empty line | Peripheral programmer drives PHI2 in software for reset, step, and debug; the halted level is low. |
| `CLOCKMODE 100KHZ` | empty line | A timer interrupt toggles the Peripheral programmer's PHI2 output at approximately 100 kHz. |
| `CLOCKMODE CPU` | empty line | Releases PHI2 to high impedance so the CPU board's own clock source can drive it. |
| `READMEMORY AAAA NNNN` | hex bytes | Read 1 to 64 bytes without wrapping the 16-bit address space. |
| `WRITEBUFFER AAAA XX ...` | empty line | Write 1 to 64 bytes. ROM writes use SST39SF040 polling. |
| `READBYTE AAAA` | one hex byte | Read one memory location. |
| `WRITEBYTE AAAA XX` | empty line | Write one memory location. A nonzero write to `$00F4` releases register capture. |
| `READREGISTER` | `AA XX YY SS RR` | Trigger the BIOS NMI monitor and return its five saved bytes. |
| `PAGEREGISTER N` | empty line | Latch ROM page `0`-`F` into the CPU board's Page Controller (requires CPU CPLD Rev 06 or later). |
| `ERASESECTOR N` | empty line | Erase one 4 KB flash sector, `0`-`7`, inside the CPU's `$8000`-`$FFFF` ROM window. |

Memory commands (`READMEMORY`, `WRITEBUFFER`, `READBYTE`, `WRITEBYTE`, `ERASESECTOR`, `ERASEPART`, `CHIPID`, `PARTTYPE`, `PAGEREGISTER`) return `FAIL Busy` while a programmer operation or `CONTINUE` is in progress, and `FAIL Halt CPU first` in `CLOCKMODE 100KHZ` (`HALT` switches to `DEBUG`). They are allowed in `CLOCKMODE CPU` so the ROM can be programmed with the CPU board's oscillator jumper fitted, but the CPU's execution is disturbed; send `HOSTRESET` afterwards.

Each memory access raises `JLINK_MODE` as the CPU CPLD's chip-select strobe: about 1 µs for RAM/ROM, and 10 µs for `$7FF0`-`$7FFF` because the PSC, Interrupt Controller and Page Controller are AVRs that poll their chip selects. After an I/O read the firmware waits a further 5 µs so the device releases the data bus before the next address is loaded. With CPU CPLD Rev 08 no chip select is active while `JLINK_MODE` is low.

`READREGISTER` requires the updated `CPU_Board_BIOS_VS` NMI handler. The firmware checks the installed ROM handler before pulsing NMI. The handler reserves zero-page `$F0` to `$F4`. While it is captured, the host may read the saved stack and memory; writing a nonzero value to `$F4` resumes the handler and stops at the interrupted opcode boundary. `STEP` and `CONTINUE` are rejected until that release.

`CONTINUE` is asynchronous so `HALT` can be received over serial. The DAP adapter must poll `DEBUGSTATUS` and send a stopped event after `BREAK` or a requested `HALT`.

`STEP`, `CONTINUE`, `CLOCKPULSES`, and `READREGISTER` require `CLOCKMODE DEBUG`. `HALT` stops JLink software execution; in `100KHZ` mode it switches to `DEBUG` and holds PHI2 low. In `CPU` mode, the Peripheral programmer cannot stop the CPU board's clock.

At power-up the firmware samples System_Clock before driving it. If the CPU board's oscillator is toggling the line (clock jumper fitted), it starts in `CLOCKMODE CPU` and leaves the pin high impedance; otherwise it starts in `CLOCKMODE DEBUG`. Switching from `CPU` to `DEBUG` or `100KHZ` returns `FAIL External clock active or line high; remove CPU board clock jumper` if the line is toggling or held high, and the clock source is left unchanged. Remove the jumper (programmer acts as the J-Link clock) before switching.

With CPU CPLD Rev 06 or later, `STEP`/`CONTINUE` briefly pull `JLINK_MODE` low (RDY low, memories deselected) while reading the address at each SYNC cycle, so the address readback buffer never drives the data bus against RAM/ROM. On CPLD Rev 05 the address read still overlaps the memory output.

Earlier V2 firmware could lose UART bytes sent back to back while the CPU
clock loop was running, so the host spaces command bytes by 3 ms until the CPU
stops. The clock loop now returns to the serial monitor as soon as a byte
arrives, and memory reads now wait for the memory access time before sampling;
both still need confirming on the connected hardware before the host pacing is
removed.
