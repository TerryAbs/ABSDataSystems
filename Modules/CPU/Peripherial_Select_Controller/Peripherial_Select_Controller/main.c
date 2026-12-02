#include <atmel_start.h>
#include "Logic/Logic.h"


//////////////////////////////////////////////////////////////////////////
//// To Use PF6 and as reset line, You need to change the FUSE bit for RSTPINCFG.
/// Here are the instructions.
/// Tools->Device Programming.
/// Read Device.
/// Select the change
///	Program the change.

/*
ATMEL-ICE
Pin	2					GND
Pin 4					+5
Pin 3					Pin 27 AVR64DD32
*/

int main(void)
{
	/* Initializes MCU, drivers and middleware */
	atmel_start_init();
	Logic_Initialize();
	//SetResetCompleteFlag();

	/* Replace with your application code */
	while (1) {
		Logic_Monitor();
	}
}
