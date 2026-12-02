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

// Z80 Side
#define Z80_ID		0xA3		// This is just a made up number with no significance.

#define PF4			0x10
#define PF3			0x08
#define PF2			0x04
#define PF0			0x01

#define PD7			0x80
#define PD6			0x40
#define PD5			0x20
#define PD4			0x10
#define PD3			0x08
#define PD2			0x04
#define PD1			0x02

#define Z80_F_DATA_IO_D7		PF0
#define Z80_D_DATA_IO_D6		PD7
#define Z80_D_DATA_IO_D5		PD6
#define Z80_D_DATA_IO_D4		PD5
#define Z80_D_DATA_IO_D3		PD4
#define Z80_D_DATA_IO_D2		PD3
#define Z80_D_DATA_IO_D1		PD2
#define Z80_D_DATA_IO_D0		PD1

#define Z80_F_IRQ			PF4			// Low
#define Z80_F_RW			PF3			// Low is write
#define Z80_F_CS			PF2			// Low

void Z80_Initialize();
void Z80_Monitor();


uint8_t ReadDataFromTheZ80();
void SetZ80_DataBus_State(enum BUS_MODES mode);
void WriteDataToTheZ80(uint8_t value);
void SetZ80IRQState(bool mode);
enum BUS_MODES GetZ80ReadWriteMode();
enum BUS_MODES TestFor_Z80_CS_High();
