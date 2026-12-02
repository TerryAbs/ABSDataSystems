/*
 * JLink.c
 *
 * Created: 06/13/2026 1:27:55 PM
 *  Author: terry
 */ 

#include "JLInk/JLink.h"
#include "../Programmer/Programmer.h"
#include "../../../Library/Delay/Delay.h"
#include "../Usart/usart_basic.h"

static bool running;
static bool addressValid;
static bool breakpointEnabled;
static bool breakpointHit;
static bool registersCaptured;
static uint16_t lastAddress;
static uint16_t breakpointAddress;
static uint8_t lastOpcode;

// Stop with PHI2 low at the next SYNC boundary, before the opcode fetch edge.
static bool ClockCycle(void)
{
	bool opcodeFetch;
	if (SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG) return false;
	Write_SystemClock_LOW;
	_delay_us(1);
	Write_SystemClock_HIGH;
	_delay_us(1);
	Write_SystemClock_LOW;
	_delay_us(1);
	opcodeFetch = (VPORTF.IN & SYNC) != 0;
	if (opcodeFetch)
	{
		// The opcode fetch is a read cycle, so RAM/ROM is driving D0-D7.
		// Pull JLNK low (CPU CPLD Rev 06+: memories off, RDY low) so U7 can
		// put the address on D0-D7 without a bus conflict. PHI2 is low, so
		// the CPU sees no clock edge while RDY is low.
		Write_JLink_Mode_LOW;
		lastAddress = (uint16_t)ReadAddress();
		Write_JLink_Mode_HIGH;
		// Memory output enable + access time before sampling the opcode.
		_delay_us(1);
		lastOpcode = (uint8_t)ReadData();
		addressValid = true;
	}
	return opcodeFetch;
}

void JLink_Initialize()
{
	running = false;
	addressValid = false;
	breakpointEnabled = false;
	breakpointHit = false;
	registersCaptured = false;
	Write_SystemClock_LOW;
	Write_BOE_HIGH;
	Write_PGM_MODE_HIGH;
	Write_JLink_Mode_HIGH;
	SetDataMode(DATAMODES_READ);
}
void ClockGenerate(uint8_t value)
{
	for(uint8_t i = 0; i < value; i++)
	{
		ClockCycle();
	}
}

void JLink_Halt(void) { running = false; breakpointHit = false; }
void JLink_Continue(void) { running = true; breakpointHit = false; }
bool JLink_IsRunning(void) { return running; }
bool JLink_BreakpointHit(void) { return breakpointHit; }
bool JLink_HasAddress(void) { return addressValid; }
uint16_t JLink_LastAddress(void) { return lastAddress; }
bool JLink_RegistersCaptured(void) { return registersCaptured; }

void JLink_ResetState(void)
{
	running = false;
	breakpointHit = false;
	registersCaptured = false;
	addressValid = false;
}

static uint8_t ReadRamByte(uint16_t address)
{
	uint8_t value;
	EnterProgrammingMode();
	value = ReadProgramByte(address);
	ExitProgrammingMode();
	return value;
}

bool JLink_CaptureRegisters(void)
{
	uint16_t vector;
	bool monitorPresent;
	if (SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG || running || Programmer_IsBusy()) return false;
	if (registersCaptured) return true;
	// An older ROM routes NMI to a dummy loop. Check the installed stub
	// before asserting NMI so READREGISTER cannot strand the CPU there.
	EnterProgrammingMode();
	vector = ReadProgramByte(0xFFFA);
	vector |= (uint16_t)ReadProgramByte(0xFFFB) << 8;
	monitorPresent = vector >= 0x8000 && vector <= 0xFFE6 &&
		ReadProgramByte(vector) == 0x85 && ReadProgramByte(vector + 1) == 0xF0 &&
		ReadProgramByte(vector + 2) == 0x86 && ReadProgramByte(vector + 3) == 0xF1 &&
		ReadProgramByte(vector + 4) == 0x84 && ReadProgramByte(vector + 5) == 0xF2 &&
		ReadProgramByte(vector + 15) == 0xA6 && ReadProgramByte(vector + 16) == 0xF1 &&
		ReadProgramByte(vector + 17) == 0xA5 && ReadProgramByte(vector + 18) == 0xF0 &&
		ReadProgramByte(vector + 19) == 0x40;
	ExitProgrammingMode();
	if (!monitorPresent) return false;
	// The BIOS NMI stub clears F4 after it has saved A, X, Y, and SP.
	EnterProgrammingMode();
	WriteProgramByte(0x00F4, 0xA5);
	ExitProgrammingMode();
	Write_NMIB_LOW;
	ClockCycle();
	Write_NMIB_HIGH;
	for (uint16_t cycles = 0; cycles < 4096; cycles += 16)
	{
		for (uint8_t i = 0; i < 16; i++) ClockCycle();
		if (ReadRamByte(0x00F4) == 0)
		{
			registersCaptured = true;
			return true;
		}
	}
	return false;
}

bool JLink_ResumeRegisters(void)
{
	if (!registersCaptured) return true;
	// The BIOS stub's first RTI belongs to this NMI. Stop at the next
	// opcode fetch, after the interrupted PC and status are restored.
	for (uint16_t cycles = 0; cycles < 4096; cycles++)
	{
		if (ClockCycle() && lastOpcode == 0x40)
		{
			registersCaptured = false;
			return JLink_Step();
		}
	}
	return false;
}

void JLink_SetBreakpoint(bool enabled, uint16_t address)
{
	breakpointEnabled = enabled;
	breakpointAddress = address;
}

bool JLink_Step(void)
{
	// A WAI/STP or a disconnected SYNC line must not lock the serial interface.
	if (SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG || Programmer_IsBusy() || registersCaptured) return false;
	running = false;
	breakpointHit = false;
	for (uint16_t cycles = 0; cycles < 4096; cycles++)
	{
		if (ClockCycle()) return true;
	}
	return false;
}

void JLink_Monitor(void)
{
	if (!running || Programmer_IsBusy() || SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG) return;
	// Keep the serial monitor responsive while the target is running: the USART
	// has only a 2-byte receive FIFO, so return as soon as a byte arrives.
	for (uint8_t cycles = 0; cycles < 4 && running && !USART_1_is_rx_ready(); cycles++)
	{
		if (ClockCycle() && breakpointEnabled && lastAddress == breakpointAddress)
		{
			running = false;
			breakpointHit = true;
		}
	}
}
