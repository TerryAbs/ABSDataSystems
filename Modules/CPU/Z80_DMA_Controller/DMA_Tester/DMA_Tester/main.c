/*
* DMA_Tester.c
*
* Created: 8/26/2024 3:50:58 PM
* Author : TERRY SCHEVKER
*/

#include <atmel_start.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <port.h>
#include "Delay/Delay.h"

/*
Here's how I connected the CPU emulator to the Test AVR64DD32 test chip.
Matched Pin for Pin with second test baord that is identical to the first.

*/

/*
ATMEL-ICE
Pin	2					GND
Pin 4					+5
Pin 3					Pin 27 AVR64DD32
*/

#define PA7			0x80
#define PA6			0x40
#define PA5			0x20
#define PA4			0x10
#define PA3			0x08
#define PA2			0x04
#define PA1			0x02
#define PA0			0x01

#define CPU_D0		PA0
#define CPU_D1		PA1
#define CPU_D2		PA2
#define CPU_D3		PA3
#define CPU_D4		PA4
#define CPU_D5		PA5
#define CPU_D6		PA6
#define CPU_D7		PA7

#define PC2			0x04
#define PC1			0x02
#define PC0			0x01

#define CPU_RWB		PC2
#define CPU_PCZ80	PC1
#define CPU_IRQBZ80	PC0

#define PF4			0x10
#define PF3			0x08
#define PF2			0x04

#define Z80_IRQ		PF4
#define Z80_RW		PF3
#define Z80_CS		PF2

#define PF0			0x01
#define PD7			0x80
#define PD6			0x40
#define PD5			0x20
#define PD4			0x10
#define PD3			0x08
#define PD2			0x04
#define PD1			0x02

#define Z80_D7		PF0
#define Z80_D6		PD7
#define Z80_D5		PD6
#define Z80_D4		PD5
#define Z80_D3		PD4
#define Z80_D2		PD3
#define Z80_D1		PD2
#define Z80_D0		PD1

static uint8_t CPU_Control_Word;
static uint8_t Z80_Control_Word;

bool IsZ80_IRQSet()
{
	bool results = true;
	if ((PORTF.IN & Z80_IRQ) != 0)
	{
		results = false;
	}
	return results;
}

void WriteZ80_Data(uint8_t value)
{
	if((value & 0x80) != 0)
	{
		PORTF.OUTSET = Z80_D7;
	}
	else
	{
		PORTF.OUTCLR = Z80_D7;
	}
	PORTD.OUT = (value << 1);
}

void Set_WriteZ80_Mode()
{
	PORTF.DIRSET = Z80_D7;
	PORTD.DIR = (Z80_D6 | Z80_D5 | Z80_D4 | Z80_D3 | Z80_D2 | Z80_D1 | Z80_D0);
}

void Set_ReadZ80_Mode()
{
	PORTF.DIRCLR = Z80_D7;
	PORTD.DIR = 0;
}

uint8_t ReadZ80_Data()
{
	uint8_t results = 0;
	results = ((PORTF.IN & Z80_D7) << 7);
	results |= (PORTD.IN >> 1);
	return results;
}

void Set_Z80_CS()
{
	Z80_Control_Word &= ~Z80_CS;
}

void Clear_Z80_CS()
{
	Z80_Control_Word |= Z80_CS;
}

void Set_Z80_RWB_WriteMode()
{
	Z80_Control_Word &= ~Z80_RW;
}

void Clear_Z80_RWB_WriteMode()
{
	Z80_Control_Word |= Z80_RW;
}

// CPU Emulation Mode function

void Set_CPU_CS()
{
	CPU_Control_Word &= ~CPU_PCZ80;
}

void Clear_CPU_CS()
{
	CPU_Control_Word |= CPU_PCZ80;
}

void Set_WriteCPU_Mode()
{
	PORTA.DIRSET = (CPU_D0 | CPU_D1 | CPU_D2 | CPU_D3 | CPU_D4 | CPU_D5 | CPU_D6 | CPU_D7);
}

void Set_ReadCPU_Mode()
{
	PORTA.DIR = 0;
}

void WriteCPU_Data(uint8_t value)
{
	PORTA.OUT = value;
}

bool IsCPU_IRQSet()
{
	bool results = true;
	if((PORTC.IN & CPU_IRQBZ80) != 0)
	{
		results  = false;
	}
	return results;
}


uint8_t ReadCPU_Data()
{
	return PORTA.IN;
}

void Set_CPU_RWB_WriteMode()
{
	CPU_Control_Word &= ~CPU_RWB;
}

void Clear_CPU_RWB_WriteMode()
{
	CPU_Control_Word |= CPU_RWB;
}


void WriteCPUControlWord()
{
	PORTC.OUT = CPU_Control_Word;
}

void WriteZ80ControlWord()
{
	PORTF.OUT = Z80_Control_Word;
}


int main(void)
{

	/* Initializes MCU, drivers and middleware */
	// This gets me the chip running at 24Mhz and
	// it also initializes all the hardware.

	atmel_start_init();
	
	CPU_Control_Word = CPU_RWB | CPU_PCZ80;
	WriteCPUControlWord();
	PORTC.DIRSET = CPU_RWB;
	PORTC.DIRSET = CPU_PCZ80;


	Z80_Control_Word = Z80_RW | Z80_CS;
	WriteZ80ControlWord();

	PORTF.DIRSET = Z80_RW;
	PORTF.DIRSET = Z80_CS;


	while (1)
	{
		printf("Testing");
		// Write the CPU side
		for(int i = 0; i < 5; i++)
		{
			Set_CPU_RWB_WriteMode();
			Set_CPU_CS();	
			Set_WriteCPU_Mode();
			WriteCPU_Data(i);
			WriteCPUControlWord();
			MicroDelay(10);

			Set_ReadCPU_Mode();
			Clear_CPU_CS();
			Clear_CPU_RWB_WriteMode();
			WriteCPUControlWord();
			MicroDelay(10);
		}
		// We should be seeing a Z80IRQ.
		if(IsZ80_IRQSet() == false)
		{
			printf("Failed");
		}
		else
		{
			Set_ReadZ80_Mode();
			Clear_Z80_RWB_WriteMode();
			for(int i = 0; i < 5; i++)
			{
				Set_Z80_CS();
				WriteZ80ControlWord();
				MicroDelay(10);
				uint8_t value = ReadZ80_Data();
				if(value != i)
				{
					printf("Failed %d", value);
				}		
				Clear_Z80_CS();	
				WriteZ80ControlWord();				
				MicroDelay(10);
			}
		}

		// Write the Z80 side
		for(int i = 0; i < 5; i++)
		{
			Set_Z80_RWB_WriteMode();
			Set_Z80_CS();	
			Set_WriteZ80_Mode();
			WriteZ80_Data(i);
			WriteZ80ControlWord();
			MicroDelay(10);

			Set_ReadZ80_Mode();
			Clear_Z80_CS();
			Clear_Z80_RWB_WriteMode();
			WriteZ80ControlWord();
			MicroDelay(10);
		}

		// We should be seeing a Z80IRQ.
		if(IsCPU_IRQSet() == false)
		{
			printf("Failed");
		}
		else
		{
			Set_ReadCPU_Mode();
			Clear_CPU_RWB_WriteMode();
			for(int i = 0; i < 5; i++)
			{
				Set_CPU_CS();
				WriteCPUControlWord();
				MicroDelay(10);
				if(ReadCPU_Data() != i)
				{
					printf("Failed");
				}
				Clear_CPU_CS();
				WriteCPUControlWord();
				MicroDelay(10);
			}
		}
	}
}
