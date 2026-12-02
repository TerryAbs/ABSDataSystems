/*
* Logic.c
*
* Created: 8/24/2024 9:25:24 PM
*  Author: TERRY SCHEVKER
*/

#include "Logic.h"
#include "Z80.h"

static enum BUS_MODES Z80_StateMachine;
// Z80 Support

uint8_t ReadDataFromTheZ80()
{
	uint8_t results = 0;
	results = ((PORTF.IN & Z80_F_DATA_IO_D7) << 7);
	results |= (PORTD.IN >> 1);
	return results;
}

void SetZ80_DataBus_State(enum BUS_MODES mode)
{
	switch(mode)
	{
		case BUS_MODES_IDLE:
		case BUS_MODES_WAITFORIDLE:
		case BUS_MODES_WRITE_TO_DMACONTROLLER:
			PORTF.DIRCLR = Z80_F_DATA_IO_D7;
			PORTD.DIR = 0;
			break;
		case BUS_MODES_READ_FROM_DMACONTROLLER:
			PORTF.DIRSET = Z80_F_DATA_IO_D7;
			PORTD.DIR = (Z80_D_DATA_IO_D6 | Z80_D_DATA_IO_D5 | Z80_D_DATA_IO_D4 | Z80_D_DATA_IO_D3 | Z80_D_DATA_IO_D2 | Z80_D_DATA_IO_D1 | Z80_D_DATA_IO_D0);
			break;
	}
}

void WriteDataToTheZ80(uint8_t value)
{
	if((value & 0x80) != 0)
	{
		PORTF.OUTSET = Z80_F_DATA_IO_D7;
	}
	else
	{
		PORTF.OUTCLR = Z80_F_DATA_IO_D7;
	}
	PORTD.OUT = (value << 1);
}

void Z80_Initialize()
{
	PORTF.OUTSET = Z80_F_IRQ;
	PORTF.DIRSET = Z80_F_IRQ;
	Z80_StateMachine = BUS_MODES_IDLE;
}

void SetZ80IRQState(bool mode)
{
	// IRQ goes low if we have data in the Buffer that needs to be sent
	if(mode)
	{
		PORTF.OUTCLR = Z80_F_IRQ;
	}
	else
	{
		PORTF.OUTSET =	Z80_F_IRQ;
	}
}

enum BUS_MODES TestFor_Z80_CS_High()
{
	enum BUS_MODES results = BUS_MODES_WAITFORIDLE;
	if((PORTF.IN & Z80_F_CS) == Z80_F_CS)
	{
		results =  BUS_MODES_IDLE;
	}
	return results;
}

enum BUS_MODES GetZ80ReadWriteMode()
{
	enum BUS_MODES results = BUS_MODES_IDLE;
	int portf = PORTF.IN & (Z80_F_RW | Z80_F_CS);
	if((portf & Z80_F_CS) == Z80_F_CS)
	{
		return results;
	}

	results = BUS_MODES_WRITE_TO_DMACONTROLLER;
	if((portf & Z80_F_RW)== Z80_F_RW)
	{
		results = BUS_MODES_READ_FROM_DMACONTROLLER;
	}
	return results;
}

void Z80_Monitor()
{
		// Test to see if we need to Invoke the Z80_IRQ
	SetZ80IRQState(Z80_IsDataWaiting());
	
	// Getting here means that the CPU is requesting some sort of Action
	// See which type
	switch(Z80_StateMachine)
	{
		case BUS_MODES_IDLE:
			SetZ80_DataBus_State(BUS_MODES_IDLE);
			Z80_StateMachine = GetZ80ReadWriteMode();
			break;
		case BUS_MODES_WRITE_TO_DMACONTROLLER:
			// Enable the Data Bus
			SetZ80_DataBus_State(BUS_MODES_WRITE_TO_DMACONTROLLER);
			// Since the CPU is sending the DMA Controller data,
			// Lets read the data and place it in the Z80 Buffer.
			Write_CPU_Buffer(ReadDataFromTheZ80());
			Z80_StateMachine = BUS_MODES_WAITFORIDLE;
			break;
		case BUS_MODES_READ_FROM_DMACONTROLLER:
			SetZ80_DataBus_State(BUS_MODES_READ_FROM_DMACONTROLLER);
			WriteDataToTheZ80(Read_Z80_Buffer());
			Z80_StateMachine = BUS_MODES_WAITFORIDLE;
			break;
		case BUS_MODES_WAITFORIDLE:
			// you're basically waiting here until CS goes high
			Z80_StateMachine = TestFor_Z80_CS_High();
			break;
	}
}