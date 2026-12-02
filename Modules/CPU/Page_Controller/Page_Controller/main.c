#include "Logic/Logic.h"

/*
	 Notes: By default this part is running at 1 MHZ. The Max Frequency with the internal clock
	 is 8 MHz.

	 There are two way to fix this. Add an external Oscillator. Which is not practical at this time.
	 Or to use Wait States. Which is my plan for the Logic decoding chip when talking to this part.

	 Once the debug mode is enabled, the ISP mode is disabled.
	 To Get back to the ISP mode.
	 1. Start the Debugger
	 2.Debug->DisableDebugWire and close.


	 Here are the instructions:
	 To Program this device to run at 8 MHz.

	 1. Change the Low Fuse value to 0xE4 from 0x64.
	 */

/*
 Using the 10 pin connector (1-10 individual wire)
 Wire		Part
 Pin 4		Pin - 20
 Pin 6		Pin - 1
 Pin 2		Pin - 10

 ISP or (SPI)
 Pin 4		Pin - 20
 Pin 6		Pin - 1
 Pin 2		Pin - 10
 Pin 1		Pin - 19
 Pin 3		Pin - 18
 Pin 9		Pin - 17
 */

int main(void)
{
	Logic_Initialize();
	
	/* Replace with your application code */
	while (1) {
		Logic_Monitor();
	}
}
