/*
* Logic.c
*
* Created: 8/24/2024 9:25:24 PM
*  Author: TERRY SCHEVKER
*/

#include "Logic.h"


static bool PriorityStatusList[NOofIRQs];	// Adjust for base 0
static char ActiveIRQ = NoActiveStatus;
void Logic_Initialize()
{
	// Default is Input. So there is nothing to configure
	// Int_Cntrl_CS
	// RWB

	PORTA.OUTSET = IRQB;
	PORTA.DIRSET = IRQB;

	// All  Input Pins need to have the Pull Added so we don't get false interrupts.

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

	// Reset the list
	for(int i = 0; i < NOofIRQs; i++)
	{
		PriorityStatusList[i] = false;
	}
}

// I looked at making this code interrupt controlled and discovery that I could not create a interrupt per bit.
// The best I could to is to have a port interrupt, then I would need to search the port for which pin caused the Interrupt.
// So I decided to just manually hand the code.

bool ReturnStatus(uint8_t value)
{
	// Test to see if the Pin is HIGH
	// Since IRQ being low is active, High means no IRQ is being requested.
	if(value != 0)
	{
		return false;
	}
	return true;
}

void ReadPorts()
{
	PriorityStatusList[PriorityList_IRQZ80]  = ReturnStatus(PORTD.IN & IRQZ80);
	PriorityStatusList[PriorityList_IRQB0]  = ReturnStatus(PORTF.IN & IRQB0);
	PriorityStatusList[PriorityList_IRQB1]  = ReturnStatus(PORTF.IN & IRQB1);
	PriorityStatusList[PriorityList_IRQB2]  = ReturnStatus(PORTF.IN & IRQB2);
	PriorityStatusList[PriorityList_IRQB3]  = ReturnStatus(PORTF.IN & IRQB3);
	PriorityStatusList[PriorityList_IRQB4]  = ReturnStatus(PORTF.IN & IRQB4);
	PriorityStatusList[PriorityList_IRQB5]  = ReturnStatus(PORTF.IN & IRQB5);
	PriorityStatusList[PriorityList_IRQB6]  = ReturnStatus(PORTD.IN & IRQB6);
	PriorityStatusList[PriorityList_IRQB7]  = ReturnStatus(PORTD.IN & IRQB7);
	PriorityStatusList[PriorityList_IRQB8]  = ReturnStatus(PORTD.IN & IRQB8);
	PriorityStatusList[PriorityList_IRQB9]  = ReturnStatus(PORTD.IN & IRQB9);
	PriorityStatusList[PriorityList_IRQB10]  = ReturnStatus(PORTD.IN & IRQB10);
	PriorityStatusList[PriorityList_IRQB11]  = ReturnStatus(PORTD.IN & IRQB11);
}

void TestForInterrupts()
{
	ActiveIRQ = NoActiveStatus;
	for(int i = 0; i < NOofIRQs; i++)
	{
		// Search the list in order and return when the first IRQ is found
		if(PriorityStatusList[i])
		{
			ActiveIRQ = i;
			break;
		}
	}
}

void Logic_Monitor()
{
	ReadPorts();
	// Search list active IRQs
	TestForInterrupts();

	// If there are any active, the ActiveIRQ will not equal the NoActiveStatus
	if(ActiveIRQ != NoActiveStatus)
	{
		PORTA.OUTCLR = IRQB;
	}
	else
	{
		PORTA.OUTSET = IRQB;
	}
	
	// Test to see if we are being asked about our Request
	if((PORTA.IN & Int_Cntrl_CS) == 0)
	{
		if((PORTA.IN & RWB) != 0)
		{
			// This code drives the data bus
			PORTC.DIRSET = (D3 | D2 | D1 | D0);
			
			// This is the value of the Interrupt.
			PORTC.OUT = ActiveIRQ;
		}
	}
	else
	{
		// this code releases this chip from the data bus
		PORTC.DIRCLR  = (D3 | D2 | D1 | D0);
	}

}