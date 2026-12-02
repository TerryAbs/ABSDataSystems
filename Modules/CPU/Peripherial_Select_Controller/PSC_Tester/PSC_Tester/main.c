/*
* PSC_Tester.c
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

CPU_Emulator			Test AVR64DD32					Output Selection
H2-9 (PD3)					Pin 31		PSC_Cntrl_CS
H2-7 (PD2)					Pin 32		RWB

H2-4  (PA1)					Pin 17		PC6   (PD7)
H2-6  (PA2)					Pin 16		PC7   (PD6)
H2-8  (PA3)					Pin 15		PC8   (PD5)
H2-10 (PA4)					Pin 14		PC9   (PD4)
H2-12 (PA5)					Pin 13		PC10  (PD3)
H2-14 (PA6)					Pin 12		PC11  (PD2)
H2-16 (PA7)					Pin 11		PCZ80 (PD1)

TP10 (PF0)					Pin 25		PC0  (PF5)
TP9	 (PF1)					Pin 24		PC1  (PF4)
TP8	 (PF2)					Pin 23		PC2  (PF3)
TP7	 (PF3)					Pin 22		PC3  (PF2)
TP6	 (PF4)					Pin 21		PC4  (PF1)
TP5  (PF5)					Pin 20		PC5  (PF0)

TP11 (PD7)					Pin 9		PCS_D3  (PC3)
TP12 (PD6)					Pin 8		PCS_D2  (PC2)
TP13 (PD5)					Pin 7		PCS_D1  (PC1)
H2-5 (PD1)					Pin 6		PCS_D0  (PC0)
*/

/*
ATMEL-ICE
Pin	2					GND
Pin 4					+5
Pin 3					Pin 27 AVR64DD32
*/

#define OutPD_PSC_Cntrl_CS	0x08
#define OutPD_RWB			0x04
/*
#define InPA_PC6			0x02
#define InPA_PC7			0x04
#define InPA_PC8			0x08
#define InPA_PC9			0x10
#define InPA_PC10			0x20
#define InPA_PC11			0x40
#define InPA_PCZ80			0x80

#define InPF_PC0			0x01
#define InPF_PC1			0x02
#define InPF_PC2			0x04
#define InPF_PC3			0x08
#define InPF_PC4			0x10
#define InPF_PC5			0x20
*/
#define OutDPC_PCS_D3		0x80
#define OutDPC_PCS_D2		0x40
#define OutDPC_PCS_D1		0x20
#define OutDPC_PCS_D0		0x02

void WriteD0_D3(uint8_t port, bool value)
{
	if(value)
	{
		PORTD.OUTSET = port;
	}
	else
	{
		PORTD.OUTCLR = port;
	}
}

void WriteSelect(uint8_t value)
{

	WriteD0_D3(OutDPC_PCS_D3, ((value & 0x08) != 0));
	WriteD0_D3(OutDPC_PCS_D2, ((value & 0x04) != 0));
	WriteD0_D3(OutDPC_PCS_D1, ((value & 0x02) != 0));
	WriteD0_D3(OutDPC_PCS_D0, ((value & 0x01) != 0));

	PORTD.OUTCLR =  OutPD_RWB;
	PORTD.OUTCLR =  OutPD_PSC_Cntrl_CS;
	MicroDelay(1);
	PORTD.OUTSET =  OutPD_PSC_Cntrl_CS;
	PORTD.OUTSET =  OutPD_RWB;
}

int ReadBack()
{
	int results = 0;

	uint8_t porta = PORTA.IN;
	results = (int) ((porta & 0xFE) << 5);

	uint8_t portf = PORTF.IN;
	results |= (int)(portf & 0x3f);

	return results;
}

struct structTranslate{
	int value;
	int results;
};

struct structTranslate TranslateList[] = {
	{ 0x1FFE, 0 },
	{ 0x1FFD, 1 },
	{ 0x1FFB, 2 },
	{ 0x1FF7, 3 },
	{ 0x1FEF, 4 },
	{ 0x1FDF, 5 },
	{ 0x1FBF, 6 },
	{ 0x1F7F, 7 },
	{ 0x1EFF, 8 },
	{ 0x1DFF, 9 },
	{ 0x1BFF, 10 },
	{ 0x17FF, 11 },
	{ 0x0FFF, 12 },
};


int TranslateResults(int value)
{
	for(int i = 0; i < 13; i++)
	{
		if(TranslateList[i].value == value)
		{
			return TranslateList[i].results;
		}
	}
	return 0;
}

int main(void)
{

	/* Initializes MCU, drivers and middleware */
	// This gets me the chip running at 24Mhz and
	// it also initializes all the hardware.

	atmel_start_init();

	PORTD.DIRSET = OutDPC_PCS_D3;
	PORTD.DIRSET = OutDPC_PCS_D2;
	PORTD.DIRSET = OutDPC_PCS_D1;
	PORTD.DIRSET = OutDPC_PCS_D0;
	
	PORTD.OUTSET =  OutPD_PSC_Cntrl_CS;
	PORTD.OUTSET=  OutPD_RWB;
	PORTD.DIRSET =  OutPD_PSC_Cntrl_CS;
	PORTD.DIRSET =  OutPD_RWB;

	WriteSelect(0xFF);		// Turns all channels off
	while (1)
	{
		for (int i = 0; i < 13; i++)
		{
			WriteSelect(i);

			int Verify = TranslateResults(ReadBack());
			if(Verify != i)
			{
				printf("Failed");
			}
		}
		printf("Next Loop");
	}
}
