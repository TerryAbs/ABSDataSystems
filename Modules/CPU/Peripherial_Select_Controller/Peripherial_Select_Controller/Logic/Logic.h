/*
* Logic.h
*
* Created: 8/24/2024 9:25:34 PM
*  Author: TERRY SCHEVKER
*/

// This chip is being used as a Programmable Logic Part.
// In this case this part is used an Interrupt Controller.

// Here's how it works.

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <port.h>
#include <stdbool.h>

#define PA2		0x04
#define PA1		0x02
#define PA0		0x01

// When this Pin is LOW, the CPU(6502) is Asking to sent the CS value for one of the Peripheral devices
#define PSC_Cntrl_CS	PA1

// This is the Read/Write Line. Typically the CPU is going to read this part.
// However, this part could be configured as Read/Write
#define RWB			PA2

#define NOofIRQs 14

#define PC3		0x08
#define PC2		0x04
#define PC1		0x02
#define PC0		0x01


#define D3		PC3
#define D2		PC2
#define D1		PC1
#define D0		PC0

#define PF5		0x20
#define PF4		0x10
#define PF3		0x08
#define PF2		0x04
#define PF1		0x02
#define PF0		0x01

#define PD7		0x80
#define PD6		0x40
#define PD5		0x20
#define PD4		0x10
#define PD3		0x08
#define PD2		0x04
#define PD1		0x02

#define PC0_CS		PF5
#define PC1_CS		PF4
#define PC2_CS		PF3
#define PC3_CS		PF2
#define PC4_CS		PF1
#define PC5_CS		PF0
#define PC6_CS		PD7
#define PC7_CS		PD6
#define PC8_CS		PD5
#define PC9_CS		PD4
#define PC10_CS		PD3
#define PC11_CS		PD2
#define PCZ80_CS	PD1

#define PA3		0x08
#define	ResetTestPoint PA3		
#define PA7		0x80
#define	sClock PA7

enum PC_Port
{
	PC_Port_PC0_CS,
	PC_Port_PC1_CS,
	PC_Port_PC2_CS,
	PC_Port_PC3_CS,
	PC_Port_PC4_CS,
	PC_Port_PC5_CS,
	PC_Port_PC6_CS,
	PC_Port_PC7_CS,
	PC_Port_PC8_CS,
	PC_Port_PC9_CS,
	PC_Port_PC10_CS,
	PC_Port_PC11_CS,
	PC_Port_PCZ80_CS
};

enum STATEMACHINE
{
	STATEMACHINE_WAITING_SELECT,
	STATEMACHINE_PROCESS,
	STATEMACHINE_WAITING_DESELECT,
};

void SetPort(uint8_t port, bool dir);
void Logic_Initialize();
void Logic_Monitor();
void ResetAllPorts();
void SetResetCompleteFlag();