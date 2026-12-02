/*
 * Logic.h
 *
 * Created: 07/06/2026 11:07:41 AM
 *  Author: terry
 */ 


#pragma once


#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <compiler.h>


#define PA7	0x80
#define PA6	0x40
#define PA5	0x20
#define PA4	0x10
#define PA3	0x08
#define PA2	0x04
#define PA1	0x02
#define PA0	0x01

#define PC3	0x08
#define PC2	0x04
#define PC1	0x02
#define PC0	0x01

#define PD7 0x80
#define PD6 0x40
#define PD5	0x20
#define PD4	0x10
#define PD3	0x08
#define PD2	0x04
#define PD1	0x02

/*
	PF7 UPDI Programming Pin
	nSystemReset processor Reset
*/

#define PF5	0x20
#define PF4	0x10
#define PF3	0x08
#define PF2	0x04
#define PF1	0x02
#define PF0	0x01


#define PageRegister_CS PA0
#define RWB				PA1

#define D0				PC0
#define D1				PC1
#define D2				PC2
#define D3				PC3

#define POW_Reset		PF5
#define nCPUReset		PF4
#define Page3			PF3
#define Page2			PF2
#define Page1			PF1
#define Page0			PF0

#define PSC_D3			PD7
#define PSC_D2			PD6
#define PSC_D1			PD5
#define PSC_D0			PD4
#define PGM_MODE		PD3


// Extra/Optional Pins
#define PG_PA2			PA2
#define PG_PA3			PA3
#define PG_PA4			PA4
#define PG_PA5			PA5
#define PG_PA6			PA6
#define PG_PA7			PA7
#define PG_PD2			PD2
#define PG_PD1			PD1

void Logic_Initialize();
void Logic_Monitor();
void CPUReset();
void ReadDataMode();
void WriteDataMode();
void WritePage();
void ReadPage();

enum POW_STATES{
	POW_STATES_BOOTING,
	POW_STATES_READY,
	POW_STATES_LOW,
	POW_STATES_HIGH,
	POW_STATES_PROCESS_REQUEST
};

enum DATASTATE{
	DATASTATE_READ,
	DATASTATE_WRITE
};