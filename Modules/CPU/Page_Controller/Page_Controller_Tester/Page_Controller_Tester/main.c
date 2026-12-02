/*
* Page_Controller_Tester.c
*
* Created: 8/26/2024 9:58:21 AM
* Author : TERRY SCHEVKER
*/


/* Notes:

In my testing I used the CPU_Emulator as the hardware test bench
I connected the following pins to the test ATTiny2313a chip.

CPU Emulator		ATTiny2313A
H2-2					POW_Reset
H2-4					PageRegister_CS
H2-6					RWB
H2-8					D1
H2-10					D0
H2-12					PageMode
H2-14					Page_0
H2-16					Page_1
*/

#include <atmel_start.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <port.h>
#include <stdbool.h>
#include "Delay.h"

#define  POW_Reset			0x01
#define  PageRegister_CS	0x02
#define  RWB				0x04
#define  D1					0x08
#define  D0					0x10
#define  PageMode			0x20
#define  Page_0				0x40
#define  Page_1				0x80
/*
Atiny2313_A Connections
#define Page_3				DDD3		// Out
#define Page_2				DDD2		// Out
#define Page_1				DDD1		// Out
#define Page_0				DDD0		// Out
*/

void TestReset()
{
	PORTA.OUTCLR = POW_Reset;
}

void ResetWrite(bool Reset_RWB)
{
	PORTA.OUTSET = PageMode;
	PORTA.OUTSET = PageRegister_CS;
	if(Reset_RWB)
	{
		PORTA.OUTSET = RWB;
	}
}

void Write(bool PGMMode)
{
	if(PGMMode)
	{
		PORTA.OUTCLR = PageMode;
	}
	else
	{
		PORTA.OUTSET = PageMode;
	}
	PORTA.OUTCLR = PageRegister_CS;
	PORTA.OUTCLR = RWB;
	 _delay_us(25);
}

void SetSingle_Page_0()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTCLR = D1;
	PORTA.OUTCLR = D0;
	Write(false);
	ResetWrite(true);
}

void SetSingle_Page_1()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTCLR = D1;
	PORTA.OUTSET = D0;
	Write(false);
	ResetWrite(true);
}

void SetSingle_Page_2()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTSET = D1;
	PORTA.OUTCLR = D0;
	Write(false);
	ResetWrite(true);
}

void SetSingle_Page_3()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTSET = D1;
	PORTA.OUTSET = D0;
	Write(false);
	ResetWrite(true);
}

void SetPGM_Page_0()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTCLR = Page_1;
	PORTA.OUTCLR = Page_0;
	Write(true);
	ResetWrite(true);
}

void SetPGM_Page_1()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTCLR = Page_1;
	PORTA.OUTSET = Page_0;
	Write(true);
	ResetWrite(true);
}

void SetPGM_Page_2()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTSET = Page_1;
	PORTA.OUTCLR = Page_0;
	Write(true);
	ResetWrite(true);
}

void SetPGM_Page_3()
{
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTSET = Page_1;
	PORTA.OUTSET = Page_0;
	Write(true);
	ResetWrite(true);
}

void SetExtended_ByteWrite(uint8_t value)
{
	if((value & 0x01) == 0x01)
	{
		PORTA.OUTSET = D1;
	}
	else
	{
		PORTA.OUTCLR = D1;
	}
	
	if((value & 0x02) == 0x02)
	{
		PORTA.OUTSET = D0;
	}
	else
	{
		PORTA.OUTCLR = D0;
	}
}

void SetExtended_PageWrite(uint8_t value)
{
	
	PORTA.OUTSET = POW_Reset;
	PORTA.OUTSET = PageMode;

	SetExtended_ByteWrite(value & 0x03);
	Write(false);
	ResetWrite(false);

	SetExtended_ByteWrite((value & 0x0C) >> 2);
	Write(false);
	ResetWrite(true);
}

int main(void)
{
	atmel_start_init();

	PORTA.DIRSET = POW_Reset;
	PORTA.DIRSET = PageRegister_CS;
	PORTA.DIRSET = RWB;
	PORTA.DIRSET = D1;
	PORTA.DIRSET = D0;
	PORTA.DIRSET = PageMode;
	PORTA.DIRSET = Page_0;
	PORTA.DIRSET = Page_1;

	PORTA.OUTSET = POW_Reset;
	PORTA.OUTSET = PageRegister_CS;
	PORTA.OUTSET = RWB;
	PORTA.OUTSET = PageMode;
	PORTA.OUTSET = Page_0;
	PORTA.OUTSET = Page_1;
	PORTA.OUTSET = D1;
	PORTA.OUTSET = D0;

	// Verify Connections
	// These appear in the order of the Port Pins on the A2313

	PORTA.OUTCLR = POW_Reset;			// DDD6
	PORTA.OUTSET = POW_Reset;
	
	PORTA.OUTCLR = PageRegister_CS;		// DDA1
	PORTA.OUTSET = PageRegister_CS;

	PORTA.OUTCLR = PageRegister_CS;		// DDA1
	PORTA.OUTCLR = RWB;					// DDB0
	PORTA.OUTSET = RWB;

	PORTA.OUTCLR = RWB;					// DDB0
	PORTA.OUTCLR = PageMode;			// DDB1
	PORTA.OUTSET = PageMode;

	PORTA.OUTCLR = D1;					// DDD5
	PORTA.OUTSET = D1;

	PORTA.OUTCLR = D0;					// DDD4
	PORTA.OUTSET = D0;

	PORTA.OUTCLR = PageMode;			// DDB1
	PORTA.OUTCLR = Page_0;				// DDB2
	PORTA.OUTSET = Page_0;

	PORTA.OUTCLR = Page_1;				// DDB3
	PORTA.OUTSET = Page_1;
	
	TestReset();

	/* Replace with your application code */
	while (1)
	{
		//if(RunOnce)
		//{

		SetSingle_Page_0();
		SetSingle_Page_1();
		SetSingle_Page_2();
		SetSingle_Page_3();
		SetPGM_Page_0();
		SetPGM_Page_1();
		SetPGM_Page_2();
		SetPGM_Page_3();
		//RunOnce = false;
		//}
		//for(int i = 0; i < 16; i++)
		//{
		//	SetExtended_PageWrite(i);
		//}
	}
}

