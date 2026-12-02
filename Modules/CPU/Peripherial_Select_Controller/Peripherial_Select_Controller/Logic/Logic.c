/*
* Logic.c
*
* Created: 8/24/2024 9:25:24 PM
*  Author: TERRY SCHEVKER
*/

#include "Logic.h"
static volatile enum STATEMACHINE stateMachine = STATEMACHINE_WAITING_SELECT;
static volatile int LastPort = -1;

void Logic_Initialize()
{
	// Default is Input. So there is nothing to configure
	// PC_Cntrl_CS
	// RWB

	// All  Input Pins need to have the Pull Added so we don't get false interrupts.

	PORTF.DIRSET =	PC0_CS;
	PORTF.DIRSET =	PC1_CS;
	PORTF.DIRSET =	PC2_CS;
	PORTF.DIRSET =	PC3_CS;
	PORTF.DIRSET =	PC4_CS;
	PORTF.DIRSET =	PC5_CS;
	PORTD.DIRSET =	PC6_CS;
	PORTD.DIRSET =	PC7_CS;
	PORTD.DIRSET =	PC8_CS;
	PORTD.DIRSET =	PC9_CS;
	PORTD.DIRSET =	PC10_CS;
	PORTD.DIRSET =	PC11_CS;
	PORTD.DIRSET =	PCZ80_CS;

	PORTF.PIN5CTRL = PORT_PULLUPEN_bm;
	PORTF.PIN4CTRL = PORT_PULLUPEN_bm;
	PORTF.PIN3CTRL = PORT_PULLUPEN_bm;
	PORTF.PIN2CTRL = PORT_PULLUPEN_bm;
	PORTF.PIN1CTRL = PORT_PULLUPEN_bm;
	PORTF.PIN0CTRL = PORT_PULLUPEN_bm;

	PORTD.PIN7CTRL = PORT_PULLUPEN_bm;
	PORTD.PIN6CTRL = PORT_PULLUPEN_bm;
	PORTD.PIN5CTRL = PORT_PULLUPEN_bm;
	PORTD.PIN4CTRL = PORT_PULLUPEN_bm;
	PORTD.PIN3CTRL = PORT_PULLUPEN_bm;
	PORTD.PIN2CTRL = PORT_PULLUPEN_bm;
	PORTD.PIN1CTRL = PORT_PULLUPEN_bm;

	ResetAllPorts();
	stateMachine = STATEMACHINE_WAITING_SELECT;	
}

void ResetAllPorts()
{
	SetPort(PC_Port_PC0_CS, true);
	SetPort(PC_Port_PC1_CS, true);
	SetPort(PC_Port_PC2_CS, true);
	SetPort(PC_Port_PC3_CS, true);
	SetPort(PC_Port_PC4_CS, true);
	SetPort(PC_Port_PC5_CS, true);
	SetPort(PC_Port_PC6_CS, true);
	SetPort(PC_Port_PC7_CS, true);
	SetPort(PC_Port_PC8_CS, true);
	SetPort(PC_Port_PC9_CS, true);
	SetPort(PC_Port_PC10_CS, true);
	SetPort(PC_Port_PC11_CS, true);
	SetPort(PC_Port_PCZ80_CS,  true);
}

void SetPort(uint8_t port, bool dir)
{
	switch(port)
	{
		case PC_Port_PC0_CS:
		if(dir)
		{
			PORTF.OUTSET = PC0_CS;
		}
		else
		{
			PORTF.OUTCLR = PC0_CS;
		}
		break;
		case PC_Port_PC1_CS:
		if(dir)
		{
			PORTF.OUTSET = PC1_CS;
		}
		else
		{
			PORTF.OUTCLR = PC1_CS;
		}
		break;
		case PC_Port_PC2_CS:
		if(dir)
		{
			PORTF.OUTSET = PC2_CS;
		}
		else
		{
			PORTF.OUTCLR = PC2_CS;
		}
		break;
		case PC_Port_PC3_CS:
		if(dir)
		{
			PORTF.OUTSET = PC3_CS;
		}
		else
		{
			PORTF.OUTCLR = PC3_CS;
		}
		break;
		case PC_Port_PC4_CS:
		if(dir)
		{
			PORTF.OUTSET = PC4_CS;
		}
		else
		{
			PORTF.OUTCLR = PC4_CS;
		}
		break;
		case PC_Port_PC5_CS:
		if(dir)
		{
			PORTF.OUTSET = PC5_CS;
		}
		else
		{
			PORTF.OUTCLR = PC5_CS;
		}
		break;
		case PC_Port_PC6_CS:
		if(dir)
		{
			PORTD.OUTSET = PC6_CS;
		}
		else
		{
			PORTD.OUTCLR = PC6_CS;
		}
		break;
		case PC_Port_PC7_CS:
		if(dir)
		{
			PORTD.OUTSET = PC7_CS;
		}
		else
		{
			PORTD.OUTCLR = PC7_CS;
		}
		break;
		case PC_Port_PC8_CS:
		if(dir)
		{
			PORTD.OUTSET = PC8_CS;
		}
		else
		{
			PORTD.OUTCLR = PC8_CS;
		}
		break;
		case PC_Port_PC9_CS:
		if(dir)
		{
			PORTD.OUTSET = PC9_CS;
		}
		else
		{
			PORTD.OUTCLR = PC9_CS;
		}
		break;
		case PC_Port_PC10_CS:
		if(dir)
		{
			PORTD.OUTSET = PC10_CS;
		}
		else
		{
			PORTD.OUTCLR = PC10_CS;
		}
		break;
		case PC_Port_PC11_CS:
		if(dir)
		{
			PORTD.OUTSET = PC11_CS;
		}
		else
		{
			PORTD.OUTCLR = PC11_CS;
		}
		break;
		case PC_Port_PCZ80_CS:
		if(dir)
		{
			PORTD.OUTSET = PCZ80_CS;
		}
		else
		{
			PORTD.OUTCLR = PCZ80_CS;
		}
		break;
	}
}

// Commands are as follows:
// Writing a value of 0xFf resets all the ports to high
// Writing a value of PC0-PCZ80 will cause the PC output pin to go low.
// All other values is ignored



void Logic_Monitor()
{
	uint8_t Port = 0;

	switch(stateMachine)
	{
		case STATEMACHINE_WAITING_SELECT:
			// Test to see if we are being asked about our Request
			if((PORTA.IN & (RWB | PSC_Cntrl_CS)) == 0)
			{
				stateMachine = STATEMACHINE_PROCESS;
			}
			break;
		case STATEMACHINE_PROCESS:
			Port = PORTC.IN & 0x0F;
			SetPort(LastPort, true);
			SetPort(Port, false);
			LastPort = Port;
			stateMachine = STATEMACHINE_WAITING_DESELECT;
			break;
		case 2:
			if((PORTA.IN & (RWB | PSC_Cntrl_CS)) != 0)
			{
				stateMachine = STATEMACHINE_WAITING_SELECT;
			}
			break;
	}
}

#include <clkctrl.h>
#include <ccp.h>
// Test point to determine when the Reset has completed.
void SetResetCompleteFlag()
{
	PORTA.DIRSET = ResetTestPoint;
	PORTA.OUTSET = ResetTestPoint;
	PORTA.DIRSET = sClock;
	ccp_write_io((void*)&(CLKCTRL.MCLKCTRLA),CLKCTRL_CLKSEL_OSCHF_gc /* Internal high-frequency oscillator */
	| 1 << CLKCTRL_CLKOUT_bp /* System clock out: Enabled */);

}
