/*
* Logic.c
*
* Created: 8/24/2024 9:25:24 PM
*  Author: TERRY SCHEVKER
*/

#include "Logic.h"
#include <avr/io.h>

int PageLookp[] = { 0x01, 0x02, 0x04, 0x08};
static enum RESETSTATEMACHINE ResetStateMachine = RESETSTATEMACHINE_TEST;

void Logic_Initialize()
{
	PORTD = (1 << Page_3) | (1 << Page_2) | (1 << Page_1) | (1 << Page_0) | !((1 << D1) | (1 << D0) | (1 << POW_Reset));
	DDRD = (1 << Page_3) | (1 << Page_2) | (1 << Page_1) | (1 << Page_0) | !((1 << D1) | (1 << D0) | (1 << POW_Reset));

	//PORTB = !(1 << RWB) | !(1 << PGM_MODE) | !(1 << PGM_PAGE_0) | !(1 << PGM_PAGE_1) | (1 << RESB);
	//DDRB = !(1 << RWB) | !(1 << PGM_MODE) | !(1 << PGM_PAGE_0) | !(1 << PGM_PAGE_1)  | (1 << RESB);
	PORTB = (1 << RESB);
	DDRB |= (1 << RESB);
	
	PORTA = !((1 << PageRegister_CS)) | (1 << nSystemReset);	
	DDRA = !((1 << PageRegister_CS)) | (1 << nSystemReset);
	
	ResetStateMachine = RESETSTATEMACHINE_RESET_NSYSTEM_RESET;
}

uint8_t ReadMSB()
{
	uint8_t index;
	if(Read_PGM_Mode())
	{
		index = Page_ReadMSB();
	}
	else
	{
		index = PIND;
		index &= 0x30;
		index >>= 2;
	}
	return index;
}

uint8_t ReadLSB()
{
	uint8_t index;
	if(Read_PGM_Mode())
	{
		index = Page_ReadLSB();
	}
	else
	{
		index = PIND;
		index &= 0x30;
		index >>= 4;
	}
	return index;
}

uint8_t Page_ReadMSB()
{
	uint8_t index;
	index = PINB;
	index &= 0x0C;
	return index;
}

uint8_t Page_ReadLSB()
{
	uint8_t index;
	index = PINB;
	index &= 0x0C;
	index >>= 2;
	return index;
}

bool Read_PGM_Mode()
{
	uint8_t index;
	index = PINB;
	index &= 0x02;
	// If low, we are in PgM_Mode
	if(index == 0)
	{
		return true;
	}
	return false;
}

bool Read_RWB_Write_Mode()
{
	uint8_t index;
	index = PINB;
	index &= 0x01;
	// If low, we are in RWB
	if(index == 0)
	{
		return true;
	}
	return false;
}

bool Read_POW_Reset_Mode()
{
	uint8_t index;
	index = PIND;
	index &= 0x40;
	// If low, we are in POW_Reset
	if(index == 0)
	{
		return true;
	}
	return false;
}

void SetClear_nSystemReset_Mode(bool mode)
{
	if(!mode)
	{
		PINA |= !(1 << nSystemReset); 
	}
	else
	{
		PINA |= (1 << nSystemReset);  // XOR bit 4 of PORTB
	}
}

void SetClear_RESB_Mode(bool mode)
{
	if(!mode)
	{
		PINB |= !(1 << RESB); 
	}
	else
	{
		PINB |= (1 << RESB);  // XOR bit 4 of PORTB
	}
}

bool Read_PageRegister_CS()
{
	uint8_t index;
	index = PINA;
	index &= 0x02;
	// If low, we are in CPU is selecting us.
	if(index == 0)
	{
		return true;
	}
	return false;
}


void WritePageRegister(uint8_t value)
{
	PORTD = PageLookp[value];
}



void delay_ms(uint16_t ms) 
{
	while (ms) {
		// Assuming a 1 MHz clock, delay of 1 ms is approximately 1000 cycles.
		// Each loop iteration takes 4 cycles (1 NOP, 1 decrement, 1 check, 1 branch)
		// So, 250 iterations of the loop gives about 1 ms delay.
		// This code is running at 8 MHz
		for (uint16_t i = 0; i < (250 * 8); i++) {
			__asm__ __volatile__("nop");
		}
		ms--;
	}
}


void Logic_Monitor()
{
	switch(ResetStateMachine)
	{
		case RESETSTATEMACHINE_TEST:
			if (Read_POW_Reset_Mode())
			{
				WritePageRegister(0);
				ResetStateMachine = RESETSTATEMACHINE_RESET_NSYSTEM_RESET;
			}
			else
			{
				// Test to see if we are being asked about our Request
				if(Read_PageRegister_CS())
				{
					if(Read_RWB_Write_Mode())
					{
						WritePageRegister(ReadLSB());
					}
				}
			}
			break;
		case RESETSTATEMACHINE_RESET_NSYSTEM_RESET:
			SetClear_RESB_Mode(false);
			SetClear_nSystemReset_Mode(false);
			delay_ms(10);
			if (!Read_POW_Reset_Mode())
			{
				ResetStateMachine = RESETSTATEMACHINE_CLEAR_NSYSTEM_RESET;
			}
			break;
		case RESETSTATEMACHINE_CLEAR_NSYSTEM_RESET:
			SetClear_nSystemReset_Mode(true);
			delay_ms(10);
			ResetStateMachine = RESETSTATEMACHINE_CLEAR_RESB;
			break;
		case RESETSTATEMACHINE_CLEAR_RESB:
			SetClear_RESB_Mode(true);
			delay_ms(10);
			ResetStateMachine=RESETSTATEMACHINE_TEST;
			break;
	}
}