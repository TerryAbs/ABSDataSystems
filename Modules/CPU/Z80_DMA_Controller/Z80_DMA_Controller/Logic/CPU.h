/*
* Logic.h
*
* Created: 8/24/2024 9:25:34 PM
*  Author: TERRY SCHEVKER
*/

// This chip is being used as a Programmable Logic Part.
// In this case this part is used an Z80 DMA Controller.

// Here's how it works.

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <port.h>
#include <stdbool.h>
#include "Logic/Logic.h"


// CPU Side


#define PA7			0x80
#define PA6			0x40	
#define PA5			0x20
#define PA4			0x10
#define PA3			0x08
#define PA2			0x04
#define PA1			0x02
#define PA0			0x01

#define PC3			0x08
#define PC2			0x04
#define PC1			0x02
#define PC0			0x01

#define CPU_DATA_IO_D7		PA7
#define CPU_DATA_IO_D6		PA6
#define CPU_DATA_IO_D5		PA5
#define CPU_DATA_IO_D4		PA4
#define CPU_DATA_IO_D3		PA3
#define CPU_DATA_IO_D2		PA2
#define CPU_DATA_IO_D1		PA1
#define CPU_DATA_IO_D0		PA0

#define CPU_IRQ				PC0
#define CPU_PCZ80			PC1
#define CPU_RWB				PC2


void CPU_Initialize();
void CPU_Monitor();
uint8_t ReadDataFromTheCPU();
void SetCPU_DataBus_State(enum BUS_MODES mode);
void WriteDataToTheCPU(uint8_t value);
void SetCPUIRQState(bool mode);
enum BUS_MODES GetCPUReadWriteMode();
enum BUS_MODES TestFor_CPU_CS_High();