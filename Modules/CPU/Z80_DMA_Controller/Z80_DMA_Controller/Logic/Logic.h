/*
* Logic.h
*
* Created: 8/24/2024 9:25:34 PM
*  Author: TERRY SCHEVKER
*/

// This chip is being used as a Programmable Logic Part.
// In this case this part is used an Z80 DMA Controller.

/* Here's how it works.

	case 1: CPU to Send data to the Z80.
			1. CPU writes to the DMA Chip
			2. The code reads the Input Buffer and Writes it to the Z80 Buffer;
			3. The Z80 Monitor then Sets the Z80_IRQ Flag telling the Z80 that data is available.
	case 2. Z80 to Send data to the CPU.
			1. Z80 writes to the DMA Chip
			2. The code reads the Input Buffer and Writes it to the CPU Buffer;
			3. The CPU Monitor then Sets the IRQB_Z80 Flag telling the CPU that data is available.
	case 3. Z80 Responses to the IRQ
			1. The Z80 Selects the DMA port.
			2. Issues a read request
			3. The Code reads the data from the Z80 Buffer and Writes it to the Z80 Port.
			4. Tests to see if all the Data has been send, if so, raises the Z80_IRQ.
	case 3. CPU Responses to the IRQB_Z80
			1. The CPU Selects the DMA port.
			2. Issues a read request
			3. The Code reads the data from the CPU Buffer and Writes it to the CPU Port.
			4. Tests to see if all the Data has been send, if so, raises the IRQB_Z80.
*/


#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <port.h>
#include <stdbool.h>

// These mode are from the CPU and Z80's perspective and not the DMA Chips.
enum BUS_MODES{
	BUS_MODES_IDLE,
	BUS_MODES_READ_FROM_DMACONTROLLER,
	BUS_MODES_WRITE_TO_DMACONTROLLER,
	BUS_MODES_WAITFORIDLE

};

#define MAXBUFFERSIZE		2048

struct structDMAController{
	int Read_Index;
	int Write_Index;
	int State_Machine;
	uint8_t buffer[MAXBUFFERSIZE + 1];		// one byte cushion
};

void Logic_Initialize();
void Logic_Monitor();

// Common
void ClearBuffer(uint8_t *buffer);
void InitializeDMAController(struct structDMAController* DMAController);

// Z80 Support
void Write_Z80_Buffer(uint8_t value);
uint8_t Read_Z80_Buffer();
bool Z80_IsDataWaiting();

// CPU Support
void Write_CPU_Buffer(uint8_t value);
uint8_t Read_CPU_Buffer();
bool CPU_IsDataWaiting();
enum BUS_MODES GetCPUReadWriteMode();