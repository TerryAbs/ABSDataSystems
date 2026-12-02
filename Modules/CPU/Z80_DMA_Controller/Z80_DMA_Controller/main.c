#include <atmel_start.h>
#include "Logic/Logic.h"
#include "Logic/Z80.h"
#include "Logic/CPU.h"

int main(void)
{
	/* Initializes MCU, drivers and middleware */
	atmel_start_init();
	Logic_Initialize();

	while (1)
	{
		Logic_Monitor();
	}
}
