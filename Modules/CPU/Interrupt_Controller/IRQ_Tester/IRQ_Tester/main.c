/*
* IRQ_Tester.c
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
H2-2 (PA0)					Pin 30		IRQB  (PA0)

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

#define OutPD_Int_Cntrl_CS	0x08
#define OutPD_RWB			0x04
#define InPA_IRQB			0x01

#define OutPF_PC0			0x01
#define OutPF_PC1			0x02
#define OutPF_PC2			0x04
#define OutPF_PC3			0x08
#define OutPF_PC4			0x10
#define OutPF_PC5			0x20

#define OutPA_PC6			0x02
#define OutPA_PC7			0x04
#define OutPA_PC8			0x08
#define OutPA_PC9			0x10
#define OutPA_PC10			0x20
#define OutPA_PC11			0x40
#define OutPA_PCZ80			0x80

#define InDPC_PCS_D3		0x80
#define InDPC_PCS_D2		0x40
#define InDPC_PCS_D1		0x20
#define InDPC_PCS_D0		0x02

void WriteIRQ(uint8_t port, bool portA, bool value)
{
	if(portA)
	{
		if(value)
		{
			PORTA.OUTSET = port;
		}
		else
		{
			PORTA.OUTCLR = port;
		}
	}else
	{
		if(value)
		{
			PORTF.OUTSET = port;
		}
		else
		{
			PORTF.OUTCLR = port;
		}
	}
}


void WriteSelect(int value)
{
	switch(value)
	{
		case 0:
			WriteIRQ(OutPF_PC0, false, true);
			WriteIRQ(OutPF_PC1, false, true);
			WriteIRQ(OutPF_PC2, false, true);
			WriteIRQ(OutPF_PC3, false, true);
			WriteIRQ(OutPF_PC4, false, true);
			WriteIRQ(OutPF_PC5, false, true);
			WriteIRQ(OutPA_PC6, true,  true);
			WriteIRQ(OutPA_PC7, true,  true);
			WriteIRQ(OutPA_PC8, true,  true);
			WriteIRQ(OutPA_PC9, true,  true);
			WriteIRQ(OutPA_PC10, true, true);
			WriteIRQ(OutPA_PC11, true, true);
			WriteIRQ(OutPA_PCZ80, true, true);
			break;
		case 1:
			WriteIRQ(OutPF_PC0, false, false);
			break;
		case 2:
			WriteIRQ(OutPF_PC1, false, false);
			break;
		case 3:
			WriteIRQ(OutPF_PC2, false, false);
			break;
		case 4:
			WriteIRQ(OutPF_PC3, false, false);
			break;
		case 5:
			WriteIRQ(OutPF_PC4, false, false);
			break;
		case 6:
			WriteIRQ(OutPF_PC5, false, false);
			break;
		case 7:
			WriteIRQ(OutPA_PC6, true,  false);
			break;
		case 8:
			WriteIRQ(OutPA_PC7, true,  false);
			break;
		case 9:
			WriteIRQ(OutPA_PC8, true,  false);
			break;
		case 10:
			WriteIRQ(OutPA_PC9, true,  false);
			break;
		case 11:
			WriteIRQ(OutPA_PC10, true, false);
			break;
		case 12:
			WriteIRQ(OutPA_PC11, true, false);
			break;
		case 13:
			WriteIRQ(OutPA_PCZ80, true, false);
			break;
	}
}

bool ReadIRQB()
{
	bool results = false;

	uint8_t porta = PORTA.IN;
	if ((porta & 0x01) == 0)
	{
		results = true;
	}
	return results;
}
uint8_t ReadIRQPort()
{
	uint8_t results = 0;
	PORTD.OUTCLR =  OutPD_Int_Cntrl_CS;
	MicroDelay(10);

	uint8_t portd = PORTD.IN;
	results = (int) ((portd & 0x02) >> 1);
	results |= (int) ((portd & 0x0E0) >> 4);

	PORTD.OUTSET =  OutPD_Int_Cntrl_CS;
	return results;
}

int main(void)
{

	/* Initializes MCU, drivers and middleware */
	// This gets me the chip running at 24Mhz and
	// it also initializes all the hardware.

	atmel_start_init();

	PORTF.OUTSET = OutPF_PC0;
	PORTF.OUTSET = OutPF_PC1;
	PORTF.OUTSET = OutPF_PC2;
	PORTF.OUTSET = OutPF_PC3;
	PORTF.OUTSET = OutPF_PC4;
	PORTF.OUTSET = OutPF_PC5;
	PORTA.OUTSET = OutPA_PC6;
	PORTA.OUTSET = OutPA_PC7;
	PORTA.OUTSET = OutPA_PC8;
	PORTA.OUTSET = OutPA_PC9;
	PORTA.OUTSET = OutPA_PC10;
	PORTA.OUTSET = OutPA_PC11;
	PORTA.OUTSET = OutPA_PCZ80;

	PORTF.DIRSET = OutPF_PC0;
	PORTF.DIRSET = OutPF_PC1;
	PORTF.DIRSET = OutPF_PC2;
	PORTF.DIRSET = OutPF_PC3;
	PORTF.DIRSET = OutPF_PC4;
	PORTF.DIRSET = OutPF_PC5;
	PORTA.DIRSET = OutPA_PC6;
	PORTA.DIRSET = OutPA_PC7;
	PORTA.DIRSET = OutPA_PC8;
	PORTA.DIRSET = OutPA_PC9;
	PORTA.DIRSET = OutPA_PC10;
	PORTA.DIRSET = OutPA_PC11;
	PORTA.DIRSET = OutPA_PCZ80;

	PORTD.OUTSET =  OutPD_Int_Cntrl_CS;
	PORTD.OUTSET =  OutPD_RWB;
	PORTD.DIRSET =  OutPD_Int_Cntrl_CS;
	PORTD.DIRSET =  OutPD_RWB;
	WriteSelect(0);

	while (1)
	{
		for (int i = 1; i < 14; i++)
		{
			WriteSelect(i);
			MicroDelay(1);
			// The above code could Generate more than one interrupt.
			while(ReadIRQB())
			{
				int Verify = ReadIRQPort();
				if(Verify != i)
				{
					printf("Failed");
				}
			MicroDelay(1);
			WriteSelect(0);
			MicroDelay(1);
			}
		}
		MicroDelay(100);
		printf("Next Loop");
	}
}
