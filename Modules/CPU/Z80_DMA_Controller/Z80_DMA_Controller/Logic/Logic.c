/*
* Logic.c
*
* Created: 8/24/2024 9:25:24 PM
*  Author: TERRY SCHEVKER
*/

#include "Logic.h"
#include "CPU.h"
#include "Z80.h"

static struct structDMAController CPU_DMAController;
static struct structDMAController Z80_DMAController;

void ClearBuffer(uint8_t *buffer)
{
	memset(buffer, 0, MAXBUFFERSIZE + 1);
}

void InitializeDMAController(struct structDMAController* DMAController)
{
	ClearBuffer(&DMAController->buffer[0]);
	DMAController->Read_Index = 0;
	DMAController->Write_Index = 0;
	DMAController->State_Machine = 0;
}

void Logic_Initialize()
{
	InitializeDMAController(&CPU_DMAController);
	InitializeDMAController(&Z80_DMAController);

	CPU_Initialize();
	Z80_Initialize();
}

// Z80 Support
void Write_Z80_Buffer(uint8_t value)
{
	Z80_DMAController.buffer[Z80_DMAController.Write_Index] = value;
	Z80_DMAController.Write_Index++;
	if(Z80_DMAController.Write_Index == MAXBUFFERSIZE)
	{
		Z80_DMAController.Write_Index = 0;
	}
}

uint8_t Read_Z80_Buffer()
{
	uint8_t results = Z80_DMAController.buffer[Z80_DMAController.Read_Index];
	Z80_DMAController.Read_Index++;
	if(Z80_DMAController.Read_Index == MAXBUFFERSIZE)
	{
		Z80_DMAController.Read_Index = 0;
	}
	return results;
}

bool Z80_IsDataWaiting()
{
	return Z80_DMAController.Write_Index == Z80_DMAController.Read_Index ? false : true;
}


// CPU Support
void Write_CPU_Buffer(uint8_t value)
{
	CPU_DMAController.buffer[CPU_DMAController.Write_Index] = value;
	CPU_DMAController.Write_Index++;
	if(CPU_DMAController.Write_Index == MAXBUFFERSIZE)
	{
		CPU_DMAController.Write_Index = 0;
	}
}

uint8_t Read_CPU_Buffer()
{
	uint8_t results = CPU_DMAController.buffer[CPU_DMAController.Read_Index];
	CPU_DMAController.Read_Index++;
	if(CPU_DMAController.Read_Index == MAXBUFFERSIZE)
	{
		CPU_DMAController.Read_Index = 0;
	}
	return results;
}

bool CPU_IsDataWaiting()
{
	return CPU_DMAController.Write_Index == CPU_DMAController.Read_Index ? false : true;
}


void Logic_Monitor()
{	
	CPU_Monitor();
	Z80_Monitor();
}