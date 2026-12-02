/*
	
	IRQ Handler

	The initial design of the CPU_Emulator was a one-one interface and
	the code used the IRQ line as an ackknowledge line to advance the statemachine of the driver.
	
	I don't think this concept needs to change.
	
	Saying that however, the challenge is to differentiate the IRQ request from a slave,
	telling the CPU that there is data waiting from a ackknowledge to move the state machine.
	
	The challege is that the CPU is interrupted and we'll be stuck in the IRQ service
	rountine until the flag is cleared.
	

*/

#include "IRQHandler.h"
#include "Data_Types.h"

static uchar IRQ_State;

void Initialize_IRQ()
{
	IRQ_State = IRQ_NONE;
	IRQ_Processing(IRQ_PROCESSING_ENABLED);
}

uchar Read_IRQ_Value()
{
	uchar results = IRQ_State;
	IRQ_State = IRQ_NONE;
	return results;
}

#ifndef _DEBUG
	#define CLI asm{cli;}	/* enable interrupt response */
	#define SEI asm{sei;}	/* disable it */
#else
	// This fakes out the Microsoft Compiler as it does not support in-line ASM code customer for the WDC Compilers.
		#define CLI		Read_IRQ_Value();
		#define SEI		Read_IRQ_Value();
#endif 


void IRQ_Processing(enum IRQ_PROCESSING state)
{

	switch (state) {
	case IRQ_PROCESSING_DISABLED:
		SEI
		break;
	case IRQ_PROCESSING_ENABLED:
		CLI
		break;
	}
}

// The interrupt controller software is designed to report the IRQ Request using a proirity order
// All we need to do is to read the request and then process it
// The IRQ Flag will be cleared once the source of the IRQ is cleared.

void IRQHandler(void)
{
	IRQ_State = INTERRUPT_CONTROLLER;
}

