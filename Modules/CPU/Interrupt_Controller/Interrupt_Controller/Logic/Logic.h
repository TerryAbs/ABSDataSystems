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

// This is an output.
// Set this pin LOW when an Interrupt request from one of the IRQ Lines is received.
// It will remain low until all Interrupts have been cleared
#define IRQB			PA0

// When this Pin is LOW, the CPU(6502) is Asking this part for the vector that caused the Interrupt.
// This data will be in the form of 4 bits D0-D3.
// When this line is HIGH, the DO-D3 as in Hi-Z or set as inputs
#define Int_Cntrl_CS	PA1

// This is the Read/Write Line. Typically the CPU is going to read this part.
// However, this part could be configured as Read/Write
#define RWB			PA2

// Note: Since all the Ports are the same, the user can set Priority of the Interrupt by just plugging the card in to the Slot where they want to have the highest Priority Response
// The order of Priority is as follows:
// IRQZ80 has the Highest followed by
// IRQB0
// IRQB1
// IRQB2
// IRQB3
// IRQB4
// IRQB5
// IRQB6
// IRQB7
// IRQB8
// IRQB9
// IRQB10
// IRQB11


enum PriorityList {
	PriorityList_IRQZ80,
	PriorityList_IRQB0,
	PriorityList_IRQB1,
	PriorityList_IRQB2,
	PriorityList_IRQB3,
	PriorityList_IRQB4,
	PriorityList_IRQB5,
	PriorityList_IRQB6,
	PriorityList_IRQB7,
	PriorityList_IRQB8,
	PriorityList_IRQB9,
	PriorityList_IRQB10,
	PriorityList_IRQB11
};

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

#define IRQZ80	PD1
#define IRQB0	PF5
#define IRQB1	PF4
#define IRQB2	PF3
#define IRQB3	PF2
#define IRQB4	PF1
#define IRQB5	PF0
#define IRQB6	PD7
#define IRQB7	PD6
#define IRQB8	PD5
#define IRQB9	PD4
#define IRQB10	PD3
#define IRQB11	PD2

#define NoActiveStatus 100

bool ReturnStatus(uint8_t value);
void Logic_Initialize();
void Logic_Monitor();
void ReadPorts();
void TestForInterrupts();