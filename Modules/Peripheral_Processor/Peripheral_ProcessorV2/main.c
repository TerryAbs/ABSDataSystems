#include <atmel_start.h>
#include <stdio.h>
#include <string.h>
#include <avr/interrupt.h>
#include "./Communications/CommPort.h"
#include "./Programmer/Programmer.h"
#include "../../Library/Delay/Delay.h"
#include "../../../Library/RTC/rtc.h"
#include "../CommandList/CommandList.h"
#include "../W65C02/W65C02_Instructions.h"
#include "../JLInk/JLink.h"
#include "../ValidateHardware/ValidateHardware.h"

/* Notes:
 The ROM chip we select has the ability to see 512K bytes of data. Unfortunately, I did not correctly design the Page_Controller with enough
 decode lines. I can work around this issue by creating a multiple write command to  the Page_Controller to get the information it needs 
 in order to decode the number of control lines. I have considered that strategy and I have decided not to implement that strategy at this time.

 There are two reason:
 1. The max size of the ROM that the processor can see is 32K, which means there are 16 Pages of ROM that can be used. Under the current
 design I can only use 4 pages which is only 1/4 of the chip. 
 2. The real question is how will I use more that one page. Until I have made that decision, this version is plenty big.

*/

/*
ATMEL-ICE
Pin	2					GND
Pin 4					+5
Pin 3					Pin 27 AVR64DD32
*/

void SetFlag()
{
	printf("Ready\n");
}

int main(void)
{
	/* Initializes MCU, drivers and middleware */
	atmel_start_init();
	
	// Initialize Serial Communications
	Initialize_CommPort();
	Hardware_Initialize();
	// This code was used to verify that the CPLD is working.
	// Not needed in the final code.
	//ValidateHardware();
	JLink_Initialize();

	Programmer_Initialize();
	CommandList_Initialize();	
	sei();
	
	while (1) {
		CommPort_Monitor();
		Command_Monitor();
		Programmer_Monitor();
		JLink_Monitor();
	}
}
