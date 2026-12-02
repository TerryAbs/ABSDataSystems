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

#include <avr/io.h>
#include <stdbool.h>

#define POW_Reset			DDD6		// In
#define nSystemReset		DDA0		// In

#define PageRegister_CS		DDA1		// In
#define RWB					DDB0		// In

#define D1					DDD5		// In
#define D0					DDD4		// In

#define PGM_MODE			DDB1		// In
#define PGM_PAGE_0			DDB2		// In
#define PGM_PAGE_1			DDB3		// In

#define Page_3				DDD3		// Out
#define Page_2				DDD2		// Out
#define Page_1				DDD1		// Out
#define Page_0				DDD0		// Out

#define RESB				DDB4		// Out
	//PORTB = (1 << TP9);
	//PORTB = 0;

enum RESETSTATEMACHINE 
{
	RESETSTATEMACHINE_TEST,
	RESETSTATEMACHINE_RESET_NSYSTEM_RESET,
	RESETSTATEMACHINE_CLEAR_NSYSTEM_RESET,
	RESETSTATEMACHINE_CLEAR_RESB
};

void delay_ms(uint16_t ms);
uint8_t ReadMSB();
uint8_t ReadLSB();
bool Read_PGM_Mode();
uint8_t Page_ReadMSB();
uint8_t Page_ReadLSB();
bool Read_RWB_Write_Mode();
bool Read_POW_Reset_Mode();
void SetClear_nSystemReset_Mode(bool mode);
void SetClear_RESB_Mode(bool mode);
bool Read_PageRegister_CS();
void WritePageRegister(uint8_t value);

void Logic_Initialize();
void Logic_Monitor();
