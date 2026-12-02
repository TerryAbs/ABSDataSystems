/*
* Logic.c
*
* Created: 8/24/2024 9:25:24 PM
*  Author: TERRY SCHEVKER
*/

#include "Logic.h"
#include "CPU.h"
static enum BUS_MODES CPU_StateMachine;

uint8_t ReadDataFromTheCPU()
{
	return PORTA.IN;
}

void SetCPU_DataBus_State(enum BUS_MODES mode)
{
	// This is from the CPU Perspective.
	// So a Write means that this code needs to read the data.
	switch(mode)
	{
		case BUS_MODES_IDLE:
		case BUS_MODES_WAITFORIDLE:
		case BUS_MODES_WRITE_TO_DMACONTROLLER:
			PORTA.DIR = 0;
			break;
		case BUS_MODES_READ_FROM_DMACONTROLLER:
			// This means that the DMA controller needs to Write to the CPU
			PORTA.DIR = (CPU_DATA_IO_D7 | CPU_DATA_IO_D6 | CPU_DATA_IO_D5 | CPU_DATA_IO_D4 | CPU_DATA_IO_D3 | CPU_DATA_IO_D2 | CPU_DATA_IO_D1 | CPU_DATA_IO_D0);
			break;
	}
}

void WriteDataToTheCPU(uint8_t value)
{
	PORTA.OUT = value;
}

void CPU_Initialize()
{
	PORTC.OUTSET = CPU_IRQ;
	PORTC.DIRSET = CPU_IRQ;
	CPU_StateMachine = BUS_MODES_IDLE;
}

void SetCPUIRQState(bool mode)
{
	// IRQ goes low if we have data in the Buffer that needs to be sent
	if(mode)
	{
		PORTC.OUTCLR = CPU_IRQ;
	}
	else
	{
		PORTC.OUTSET =	CPU_IRQ;
	}
}

enum BUS_MODES TestFor_CPU_CS_High()
{
	enum BUS_MODES results = BUS_MODES_WAITFORIDLE;
	if((PORTC.IN & CPU_PCZ80) == CPU_PCZ80)
	{
		results =  BUS_MODES_IDLE;
	}
	return results;
}

enum BUS_MODES GetCPUReadWriteMode()
{
	enum BUS_MODES results = BUS_MODES_IDLE;
	int portc = PORTC.IN & (CPU_RWB | CPU_PCZ80);
	if((portc & CPU_PCZ80)  == CPU_PCZ80)
	{
		return results;
	}

	results = BUS_MODES_WRITE_TO_DMACONTROLLER;
	if((portc & CPU_RWB) == CPU_RWB)
	{
		results = BUS_MODES_READ_FROM_DMACONTROLLER;
	}
	return results;
}

void CPU_Monitor()
{
	// Test to see if we need to Invoke the CPU_IRQ
	SetCPUIRQState(CPU_IsDataWaiting());

	// Next, lets test to see if the CPU wants access to the DMA
	// See which type
	switch(CPU_StateMachine)
	{
		case BUS_MODES_IDLE:
			SetCPU_DataBus_State(BUS_MODES_IDLE);
			CPU_StateMachine = GetCPUReadWriteMode();
			break;
		case BUS_MODES_WRITE_TO_DMACONTROLLER:
			// Enable the Data Bus
			SetCPU_DataBus_State(BUS_MODES_WRITE_TO_DMACONTROLLER);
			// Since the CPU is sending the DMA Controller data,
			// Lets read the data and place it in the Z80 Buffer.
			Write_Z80_Buffer(ReadDataFromTheCPU());
			CPU_StateMachine = BUS_MODES_WAITFORIDLE;
			break;
		case BUS_MODES_READ_FROM_DMACONTROLLER:
			SetCPU_DataBus_State(BUS_MODES_READ_FROM_DMACONTROLLER);
			WriteDataToTheCPU(Read_CPU_Buffer());
			CPU_StateMachine = BUS_MODES_WAITFORIDLE;
			break;
		case BUS_MODES_WAITFORIDLE:
			// you're basically waiting here until CS goes high
			CPU_StateMachine = TestFor_CPU_CS_High();
			break;
	}
}