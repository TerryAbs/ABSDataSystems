/*
 * Hardware.c
 *
 * Created: 06/13/2026 2:01:12 PM
 *  Author: terry
 */ 

#include "Hardware/Hardware.h"
#include "../Programmer/Programmer.h"
#include "../../Library/Delay/Delay.h"
#include "../Config/clock_config.h"
#include <avr/interrupt.h>
#include <avr/io.h>

static volatile enum SYSTEM_CLOCK_MODE systemClockMode = SYSTEM_CLOCK_MODE_DEBUG;

ISR(TCB1_INT_vect)
{
	if (systemClockMode == SYSTEM_CLOCK_MODE_100KHZ)
		PORTD.OUTTGL = SYSTEMCLOCK;
	TCB1.INTFLAGS = TCB_CAPT_bm;
}

enum SYSTEM_CLOCK_MODE SystemClock_GetMode(void)
{
	return systemClockMode;
}

// True when something on the CPU board is toggling System_Clock (its
// oscillator jumper is fitted). PD2 must be an input when this is called.
static bool ExternalClockPresent(void)
{
	uint8_t seen = 0;
	for (uint16_t i = 0; i < 1000 && seen != 0x03; i++)
		seen |= (VPORTD.IN & SYSTEMCLOCK) ? 0x02 : 0x01;
	return seen == 0x03;
}

bool SystemClock_SetMode(enum SYSTEM_CLOCK_MODE mode)
{
	uint8_t savedSreg = SREG;
	cli();

	// Stop and mask the timer before changing ownership of the shared clock line.
	TCB1.CTRLA = 0;
	TCB1.INTCTRL = 0;
	TCB1.INTFLAGS = TCB_CAPT_bm;

	if (mode != SYSTEM_CLOCK_MODE_CPU && systemClockMode == SYSTEM_CLOCK_MODE_CPU)
	{
		// DEBUG and 100KHZ both drive the net. Waiting for a low level is not
		// enough while the CPU board's oscillator is still connected, so refuse
		// if the line is toggling (jumper fitted) or held high.
		PORTD.OUTCLR = SYSTEMCLOCK;
		if (ExternalClockPresent() || (VPORTD.IN & SYSTEMCLOCK))
		{
			SREG = savedSreg;
			return false;
		}
	}

	switch (mode)
	{
		case SYSTEM_CLOCK_MODE_DEBUG:
			// Debug code owns PHI2 and leaves it low while halted.
			PORTD.OUTCLR = SYSTEMCLOCK;
			PORTD.DIRSET = SYSTEMCLOCK;
			break;

		case SYSTEM_CLOCK_MODE_100KHZ:
			// A 200 kHz interrupt toggles the output at 100 kHz.
			PORTD.OUTCLR = SYSTEMCLOCK;
			PORTD.DIRSET = SYSTEMCLOCK;
			TCB1.CTRLB = TCB_CNTMODE_INT_gc;
			TCB1.CNT = 0;
			TCB1.CCMP = (uint16_t)((F_CPU / 200000UL) - 1UL);
			TCB1.INTCTRL = TCB_CAPT_bm;
			TCB1.CTRLA = TCB_CLKSEL_DIV1_gc | TCB_ENABLE_bm;
			break;

		case SYSTEM_CLOCK_MODE_CPU:
			// Leave the net high impedance for the CPU board's clock source.
			PORTD.OUTCLR = SYSTEMCLOCK;
			PORTD.PIN2CTRL &= (uint8_t)~PORT_PULLUPEN_bm;
			PORTD.DIRCLR = SYSTEMCLOCK;
			break;

		default:
			SREG = savedSreg;
			return false;
	}

	systemClockMode = mode;
	SREG = savedSreg;
	return true;
}

void SetDataMode(enum DATAMODES mode)
{
	// Define masks at compile-time to ensure zero overhead for the OR operations
	const uint8_t MASK_D = (DATA_D7 | DATA_D6 | DATA_D5 | DATA_D4);
	const uint8_t MASK_A = (DATA_D3 | DATA_D2 | DATA_D1 | DATA_D0);

	switch(mode)
	{
		case DATAMODES_OFFLINE:
		case DATAMODES_READ:
			// One write clears all specified bits on Port D
			PORTD.DIRCLR = MASK_D;
			// One write clears all specified bits on Port A
			PORTA.DIRCLR = MASK_A;
			break;

		case DATAMODES_WRITE:
			// One write sets all specified bits on Port D
			PORTD.DIRSET = MASK_D;
			// One write sets all specified bits on Port A
			PORTA.DIRSET = MASK_A;
			break;

		default:
		// Good practice to handle unexpected enum values
		break;
	}
}

void ResetCPU()
{
	/*
	The Reset (RESB) input is used to initialize the microprocessor and start program execution. The RESB
	signal must be held low for at least two clock cycles after VDD reaches operating voltage. Ready (RDY)
	has no effect while RESB is being held low. All Registers are initialized by software except the Decimal
	and Interrupt disable mode select bits of the Processor Status Register (P) are initialized by hardware.
	When a positive edge is detected, there will be a reset sequence lasting seven clock cycles. The
	program counter is loaded with the reset vector from locations FFFC (low byte) and FFFD (high byte).
	This is the start location for program control. RESB should be held high after reset for normal operation.
	*/
	// This resets the CPU Via the Page Controller.
	Write_Host_Reset_LOW;
	// then wait. the POW reset line has a capacitor as part of the debounce circuit.
	// and it needs time to discharge
	_delay_ms(100);
	SystemClock(2);
	Write_Host_Reset_HIGH;
	// The Page Controller holds reset for another 200 ms after release.
	_delay_ms(300);
	SystemClock(7);
}



/*
	Set the ROM page (0-15) through the CPU board's Page Controller.
	With PGM_Mode low, CPU CPLD Rev 06 and later force PGR_CS low while Page_Register
	(PGREN) is low. While selected, the Page Controller copies A0-A3 (via the
	CPLD PCS_D3..D0 outputs) into its page lines. It polls PGR_CS in its main
	loop, so the select is held long enough for it to see it.
	(On CPLD Rev 05 PGREN is unused and this has no effect.)
*/
void Write_Page_Command(uint8_t value)
{
	EnterProgrammingMode();
	// A0-A3 = page; JLNK stays low, so RAM/ROM/I-O are not selected.
	WriteAddress((uint16_t)(value & 0x0F));
	Write_Page_Register_LOW;
	_delay_us(100);
	Write_Page_Register_HIGH;
	ExitProgrammingMode();
}

// Initialization of hardware will occur in the order of the pins on the schematic
// Except for the data buss

// Each output level is written before the pin is made an output, so the
// active-low controls (BOE#, PGM_Mode, JLink_Mode, ...) never glitch low; the
// R1/R3 pull-ups hold them high until then.
void Hardware_Initialize()
{
	// Data Bus
	SetDataMode(DATAMODES_OFFLINE);

	Low_Address_Clock_HIGH;
	High_Address_Clock_HIGH;
	PORTA.DIRSET = LOW_ADDRESS_CLK | HIGH_ADDRESS_CLK;

	// Pulse the address latches' clear.
	WriteLATCH_LOW;
	PORTA.DIRSET = LATCH_CLR;
	WriteLATCH_HIGH;

	Write_TLA_Clock_HIGH;
	PORTA.DIRSET = TLA_CLK;

	Write_Page_Register_HIGH;
	PORTF.DIRSET = PAGE_REGISTER;

	PORTF.DIRCLR = SYNC;

	Write_NMIB_HIGH;
	PORTF.DIRSET = NMIB;

	Write_PGM_MODE_HIGH;
	PORTF.DIRSET = PGM_MODE;

	// Open-drain: released (input) with R2 pulling it high.
	PORTF.OUTCLR = n_HOST_RESET;
	Write_Host_Reset_HIGH;

	Write_BOE_HIGH;
	PORTF.DIRSET = N_BOE;

	// The CPU owns RWB while PGM_Mode is high; EnterProgrammingMode drives it.
	Write_RWB_HIGH;
	RWB_Release();

	// If the CPU board's oscillator is driving System_Clock (jumper fitted),
	// start in CPU clock mode and leave the pin an input. Otherwise start in
	// DEBUG mode with PHI2 held low while halted.
	Write_SystemClock_LOW;
	PORTD.DIRCLR = SYSTEMCLOCK;
	if (ExternalClockPresent())
	{
		systemClockMode = SYSTEM_CLOCK_MODE_CPU;
	}
	else
	{
		PORTD.DIRSET = SYSTEMCLOCK;
		systemClockMode = SYSTEM_CLOCK_MODE_DEBUG;
	}

	Write_JLink_Mode_HIGH;
	PORTD.DIRSET = JLINK_MODE;

	Read_Address_Low_HIGH;
	Read_Address_High_HIGH;
	PORTC.DIRSET = ADDRESS_READ_LOW | ADDRESS_READ_HIGH;
}

void SystemClock(uint8_t value)
{
	if (systemClockMode != SYSTEM_CLOCK_MODE_DEBUG) return;

	// If our CPU is Running a 24 MHz and the max W65C02 is 14 MHZ
	// We need to be careful not to over run the clock.
	for(uint8_t i = 0; i < value; i++)
	{
		Write_SystemClock_HIGH;
		_delay_us(1);
		Write_SystemClock_LOW;
		_delay_us(1);
	}
}
