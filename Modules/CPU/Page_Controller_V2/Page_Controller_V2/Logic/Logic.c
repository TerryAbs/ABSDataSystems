/*
 * Logic.c
 *
 * Created: 07/06/2026 11:07:30 AM
 *  Author: terry
 */ 
#include "../../../../Library/Delay/delay.h"
#include "../Logic/Logic.h"

static volatile enum POW_STATES POW_ResetButtonState = POW_STATES_BOOTING;
static volatile uint8_t PageRegister;
static volatile enum DATASTATE DataBusState;

void Logic_Initialize()
{
	// System Reset
	PORTF.DIRCLR = POW_Reset;
	PORTF.PIN5CTRL = PORT_ISC_BOTHEDGES_gc;
	
	// CPU Reset and Pages
	PORTF.DIRSET =	(nCPUReset | Page3 | Page2 | Page1 | Page0);
	// By Default place the CPU in Reset
	PORTF.OUTCLR =	nCPUReset;
	
	
	// Page Input from CPLD Command
	PORTD.DIRCLR = (PSC_D3 | PSC_D2 | PSC_D1 | PSC_D0 | PGM_MODE);
	
	ReadDataMode();
	
	// Control Input
	PORTA.DIRCLR = PageRegister_CS | RWB;

	POW_ResetButtonState = POW_STATES_READY;
	
	// Always assume when first booting page 0
	PageRegister = 0;
	WritePage();
}

void CPUReset()
{
	PORTF.OUTCLR =	nCPUReset;
	_delay_ms(200);
	PORTF.OUTSET =	nCPUReset;
}

void ReadDataMode()
{
	// Page input on Data.
	PORTC.DIRCLR = D3 | D2 | D1 | D0;
	DataBusState = DATASTATE_READ;
}

void WriteDataMode()
{
	// Page output on Data.
	PORTC.DIRSET = D3 | D2 | D1 | D0;
	DataBusState = DATASTATE_WRITE;
}


void WritePage()
{
	PORTF.OUT = PageRegister;
}

void ReadPage()
{
	// Is this mode.
	// We need to drive the data bus
	WriteDataMode();
	PORTC.OUT = PageRegister;
}

ISR(PORTF_PORT_vect)
{
	// This is a sort of state machine where we are making sure the change
	// is happening in order. The circuit has a capacitor on it and that should
	// Handle the debounce.
	// If it does not, that we can had a debounce state in this code.
	
	// See if the POW_Reset went low.
	if((PORTF.IN & POW_Reset) == 0)
	{
		// Place the process in reset
		PORTF.OUTCLR =	nCPUReset;
		POW_ResetButtonState = POW_STATES_LOW;
	}
	// See if the POW_Reset went back high.
	if((PORTF.IN & POW_Reset) != 0)
	{
		if(POW_ResetButtonState == POW_STATES_LOW)
		{
			POW_ResetButtonState = POW_STATES_PROCESS_REQUEST;
		}
	}
	VPORTF.INTFLAGS = POW_Reset;
}

void Logic_Monitor()
{
	// This value is set in a interrupt.
	
	if(POW_ResetButtonState == POW_STATES_PROCESS_REQUEST)
	{
		CPUReset();
		POW_ResetButtonState = POW_STATES_READY;
	}
	
	// Test to see if we are selected.
	if((PORTA.IN & PageRegister_CS) == 0)
	{
		// We have to modes.
		// Normal and Programming.
		if((PORTD.IN & PGM_MODE) != 0)
		{
			// is the CPU Read or Writing the page value.
			if((PORTA.IN & RWB) != 0)	// Reading
			{	
				ReadPage();
			}
			else
			{
				//ReadDataMode();
				PageRegister = PORTC.IN;
				WritePage();
			}			
		}
		else
		{
			// Programming Mode
			uint8_t value = PORTD.IN & (PSC_D3 | PSC_D2 | PSC_D1 | PSC_D0);
			PageRegister = (value >> 4);
			WritePage();
		}
	}
	else
	{
		//  We need to drive the bus allowing the CPU Time to read the data.
		// once this part is no longer selected. test to see if we need to get off the data bus
		if(DataBusState == DATASTATE_WRITE)
		{
			ReadDataMode();
		}
	}
}