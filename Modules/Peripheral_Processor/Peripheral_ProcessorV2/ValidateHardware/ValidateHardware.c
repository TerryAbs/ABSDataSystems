/*
 * ValidateHardware.c
 *
 * Created: 06/20/2026 8:54:37 AM
 *  Author: terry
 */ 

#include "ValidateHardware/ValidateHardware.h"
#include "../Hardware/Hardware.h"
#include "../Programmer/Programmer.h"
#include "../../../Library/Delay/Delay.h"

// The purpose of this code is to verify that the CPLD on the CPU
// Board works. For at least the basic functions.
// This code will no be needed in the final version
// First set of instructions is to verify the CS's at the different memory map
// areas.
void ValidateHardware()
{

/*

	while(1)
	{
		CLPDTest();
		TestAddressLines();	
	}
*/
	CLPDTest();
	SystemClockTest();
	ResetCPU();
	PageRegisterTest();
	Peripheral_Select_Controller();
	Interrupt_Controller();
	ExecuteInstruction();
}

void ExecuteInstruction()
{
	HostReset();
	// This code clocks the processor until the Sync
	while(1)	
	{
		HostReset();
		SystemClock(10);
	}
}

void TestAddressLines()
{
	uint16_t address = 0;
	EnterProgrammingMode();
	while(address != 0xFFFF)
	{
		WriteProgramByte(address,0);
		address++;
	}
	ExitProgrammingMode();	
}

void CLPDTest()
{
	EnterProgrammingMode();
	Write_PGM_MODE_HIGH;
	// This tells the CPLD that the Peripheral Processor is in control of the CPU Board

	Write_PGM_MODE_LOW;
	// This places U1 in the mode to drive the address bus
	Write_BOE_LOW;
/*
	This map is taken from the CPLD code
	   Memory map, CPU-visible:
	   0x0000 - 0x7FEF : RAM
	   0x7FF0 - 0x7FFD : Peripheral Select Controller
	   0x7FFE          : Interrupt Controller
	   0x7FFF          : Page Register
	   0x8000 - 0xFFFF : ROM
*/

	Write_PGM_MODE_LOW;
	WriteAddress(0x0000);
	WriteAddress(0x007F);
	WriteAddress(0x07F0);
	WriteAddress(0x7FFF);
		
	// Ram
	WriteAddress(0x0000);
	// ROM
	WriteAddress(0x8000);
	// Peripheral Select Controller (0-12)
	WriteAddress(0x7FF0);
	WriteAddress(0x7FF1);
	WriteAddress(0x7FF2);
	WriteAddress(0x7FF3);
	WriteAddress(0x7FF4);
	WriteAddress(0x7FF5);
	WriteAddress(0x7FF6);
	WriteAddress(0x7FF7);
	WriteAddress(0x7FF8);
	WriteAddress(0x7FF9);
	WriteAddress(0x7FFA);
	WriteAddress(0x7FFB);
	WriteAddress(0x7FFC);
	WriteAddress(0x7FFD);
	// Interrupt Controller
	WriteAddress(0x7FFE);
	// Page Register
	WriteAddress(0x7FFF);

	// restore values
	Write_PGM_MODE_HIGH;
	Write_BOE_HIGH;	
	ExitProgrammingMode();	
}
void SystemClockTest()
{
	// Using Write_PGM_MODE_LOW to trigger Logic Analyzer
	// in Debug mode this was about 1.14 MHz
	// in Release mode this was about 2.64 MHz
	Write_PGM_MODE_LOW;
	SystemClock(100);
	Write_PGM_MODE_HIGH;
}

void PageRegisterTest()
{
	// This section of code will test the CPU Side of the Page_Register chip 
	// to see if we can right the page data via data bus and get the Page values
	// set on the ROM side
	
	// Using Write_PGM_MODE_LOW to trigger Logic Analyzer
	Write_PGM_MODE_LOW;

	// Test Setting Pages based on Data side
	Write_PGM_MODE_HIGH;
	
	// This places U1 in the mode to drive the address bus
	Write_BOE_LOW;
	// In JLink Mode, the CPU is in High Impedance and the ROM and RAM OE are high
	Write_JLink_Mode_LOW;
	
	for(uint8_t i = 0; i < 16; i++)
	{
		WriteProgramByte(0x7FFF, (uint16_t) i);
	}

	// This is the test for the Programming Mode.
	Write_JLink_Mode_HIGH;
	Write_PGM_MODE_LOW;
	// Test Data Side6
	// This places U1 in the mode to drive the address bus
	for(uint8_t i = 0; i < 16; i++)
	{
		Write_Page_Command(i);
	}
	
// This places U1 in the mode to drive the address bus
	Write_BOE_HIGH;
	// Test Setting Pages based on Programmer side
}

void Peripheral_Select_Controller()
{
	Write_PGM_MODE_HIGH;
	// This tells the CPLD that the Peripheral Processor is in control of the CPU Board

	
	Write_PGM_MODE_LOW;
	// This places U1 in the mode to drive the address bus
	Write_BOE_LOW;
/*
	This map is taken from the CPLD code
	   Memory map, CPU-visible:
	   0x0000 - 0x7FEF : RAM
	   0x7FF0 - 0x7FFD : Peripheral Select Controller
	   0x7FFE          : Interrupt Controller
	   0x7FFF          : Page Register
	   0x8000 - 0xFFFF : ROM
*/
	
	// Use the JLink feature to disable the ROM and RAM
	Write_JLink_Mode_LOW;
	// Peripheral Select Controller (0-12)
	WriteAddress(0x7FF0);
	MilliDelay(250);
	WriteAddress(0x7FF1);
	MilliDelay(250);
	WriteAddress(0x7FF2);
	MilliDelay(250);
	WriteAddress(0x7FF3);
	MilliDelay(250);
	WriteAddress(0x7FF4);
	MilliDelay(250);
	WriteAddress(0x7FF5);
	MilliDelay(250);
	WriteAddress(0x7FF6);
	MilliDelay(250);
	WriteAddress(0x7FF7);
	MilliDelay(250);
	WriteAddress(0x7FF8);
	MilliDelay(250);
	WriteAddress(0x7FF9);
	MilliDelay(250);
	WriteAddress(0x7FFA);
	MilliDelay(250);
	WriteAddress(0x7FFB);
	MilliDelay(250);
	WriteAddress(0x7FFC);
	MilliDelay(250);
	WriteAddress(0x7FFD);
	MilliDelay(250);
	// Interrupt Controller
	WriteAddress(0x7FFE);
	MilliDelay(250);
	// Page Register
	WriteAddress(0x7FFF);
	MilliDelay(250);

	// restore values
	Write_JLink_Mode_HIGH;
	Write_PGM_MODE_HIGH;
	Write_BOE_HIGH;	
}

uint8_t static volatile value = 0;
void Interrupt_Controller()
{
	
	// This code Tests reading back the IQB from the Interrupt Controller.
		
	// This places U1 in the mode to drive the address bus
	Write_BOE_LOW;
	
	// In JLink Mode, the CPU is in High Impedance and the ROM and RAM OE are high
	Write_JLink_Mode_LOW;
	while(1)
	{
 		Write_PGM_MODE_LOW;
		Write_PGM_MODE_HIGH;
		// This value is only the lower 4 bits.
		value = (ReadProgramByte(0x7FFE) & 0x0F);
		// You need to perform some other action to reset the Interrupt controller,
		// just like you would in the real world by taking the value and storing it in memory or executing
		// Interrupt code
		WriteAddress(0x7FF0);
	}
}