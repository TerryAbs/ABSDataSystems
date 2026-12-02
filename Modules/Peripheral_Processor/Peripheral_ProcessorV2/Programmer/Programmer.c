/*
* Programmer.c
*
* Created: 8/20/2024 6:04:26 AM
*  Author: TERRY SCHEVKER
*/

/*
	Version 1.2 Control logic
	Note: There is a 4th option PGM_Mode = H and Jlink = L (which us currently not used)

	Inputs Ignored, Unless in Jlink = L
			PRGM_RAM_ROM_CS
			PRGM_RAM_ROM

	1. PGM_Mode = H and JLink = H. This hardware is essential is removed from the circuit
	2. PGM_Mode = L and JLink = H. We are ROM Programming mode.
			Inputs Ignored
				PRGM_RAM_ROM_CS
				PRGM_RAM_ROM
	3. PGM_Mode = L and JLink = L. In this mode, we are able to Read back the CPU Address Bus and Data Bus, and RWB State??
		To Read. 
			Step 1: Reads the A0-A7
				BOE = High
				Address_Read_Low = L
				Address_Read_High = H				
			Step 2: Reads the A8-A15
				BOE = High
				Address_Read_Low = H
				Address_Read_High = L				
			Step 3: Reads the D0-D7
				BOE = High
				Address_Read_Low = H
				Address_Read_High = H				
		To Write Data to RAM
			RAM = H
			ROM = L
			CS = L Part Select in either ROM or RAM Depending on PRGM_RAM_ROM value.
			PRGM_RAM_ROM_CS	
			PRGM_RAM_ROM
*/			

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Programmer.h"
#include "SST39SF040/SST39SF040.h"
#include "../../Library/Delay/Delay.h"
#include "../Communications/CommPort.h"
#include "../Hardware/Hardware.h"
#include "../JLInk/JLink.h"

// Only touched from the main loop (no ISR), so these do not need to be volatile.
static struct structCmdBlock CmdBlock;
static enum PROGRAMMINGMODE ProgrammingModeStateMachine;
static enum PROGRAMMED_RESPONSE  programmedResponse  = PROGRAMMED_RESPONSE_NONE;

void Programmer_Initialize()
{
	// All the hardware presets is no handled
	// Bu the Hardware_Initialize Code
	// not in circuit state.

	ExitProgrammingMode();
	CmdBlock.Address = 0;
	CmdBlock.Page = 0;

	ClearCmdBlockBuffer();
	ProgrammingModeStateMachine = PROGRAMMINGMODE_IDLE;
	programmedResponse = PROGRAMMED_RESPONSE_NONE;
}

/*
	Bus hand-over order (CPU CPLD V2: BE = PGM, RDY = JLNK, MEMEN = PGM # JLNK).
	JLNK must be low whenever PGM is low and nobody is driving the address bus or
	RWB; otherwise RAM/ROM are selected by floating lines and a floating RWB
	(wired to the memories' WE#) can cause a spurious write.
*/
void EnterProgrammingMode()
{
	SetDataMode(DATAMODES_OFFLINE);
	// RDY low (CPU pauses); memories still decode the CPU's driven address.
	Write_JLink_Mode_LOW;
	// BE low: CPU releases A0-A15, D0-D7, RWB. MEMEN is now 0.
	Write_PGM_MODE_LOW;
	_delay_us(1);
	// Take RWB, then the address bus (U1).
	RWB_Drive();
	Write_BOE_LOW;
}

void ExitProgrammingMode()
{
	// Deselect memories, then release every line the programmer drives.
	Write_JLink_Mode_LOW;
	SetDataMode(DATAMODES_OFFLINE);
	Write_BOE_HIGH;
	RWB_Release();
	// BE high: the CPU drives the bus again.
	Write_PGM_MODE_HIGH;
	// Release RDY last so CPU clock pulses can advance it.
	Write_JLink_Mode_HIGH;
}

void HostReset()
{
	ResetCPU();
}
void ClearCmdBlockBuffer()
{
	for(int i = 0; i < MAXDATASIZE; i++)
	{
		CmdBlock.Data[i] = 0;
	}
}

/*
	The CPU board's I/O devices (PSC, Interrupt Controller, Page Controller)
	are AVRs that poll their chip selects, so an access to $7FF0-$7FFF holds
	the JLink_Mode strobe longer than a RAM/ROM access does.
*/
#define IO_PAGE_START			0x7FF0
#define IO_PAGE_END				0x7FFF
#define MEMORY_STROBE_US		1
#define IO_STROBE_US			10
// After an I/O read, time for the device to see its CS go high and release D0-D3.
#define IO_RELEASE_US			5

// Address currently held in the B1/B2 latches.
static uint16_t latchedAddress;

static bool LatchedAddressIsIO(void)
{
	return latchedAddress >= IO_PAGE_START && latchedAddress <= IO_PAGE_END;
}

// Hold JLink_Mode high (the CPLD chip-select strobe) long enough for the device.
static void StrobeDelay(void)
{
	if (LatchedAddressIsIO())
		_delay_us(IO_STROBE_US);
	else
		_delay_us(MEMORY_STROBE_US);
}

// B1/B2 (74HCS273) latch D0-D7 on the rising edge of Low/High_Address_Clk.
void WriteAddress(uint16_t value)
{
	latchedAddress = value;
	// Set the output latch before enabling the drivers to avoid a glitch.
	WriteData((uint8_t)value);
	SetDataMode(DATAMODES_WRITE);
	Low_Address_Clock_LOW;
	Low_Address_Clock_HIGH;
	WriteData((uint8_t)(value >> 8));
	High_Address_Clock_LOW;
	High_Address_Clock_HIGH;
}

// U7 places A0-A7 (Address_Read_Low) or A8-A15 (Address_Read_High) on D0-D7.
int ReadAddress()
{
	uint8_t val_L;
	uint8_t val_H;
	SetDataMode(DATAMODES_READ);
	Write_BOE_HIGH;
	Read_Address_Low_LOW;
	_delay_us(1);
	val_L = ReadData();
	Read_Address_Low_HIGH;
	Read_Address_High_LOW;
	_delay_us(1);
	val_H = ReadData();
	Read_Address_High_HIGH;
	return ((int)val_H << 8) | val_L;
}

bool Programmer_IsBusy(void)
{
	return ProgrammingModeStateMachine != PROGRAMMINGMODE_IDLE;
}

/*
	Gate for every command that takes the CPU board's bus. Sends the FAIL
	response and returns false when the bus cannot be used:
	- a programmer operation or CONTINUE is in progress;
	- 100KHZ clock mode: the software clock would keep advancing the CPU while
	  its bus is disconnected. HALT switches back to DEBUG.
	In CPU clock mode access is allowed (ROM programming with the oscillator
	jumper fitted), but the CPU's execution is disturbed; HOSTRESET afterwards.
*/
bool Programmer_CheckBusAvailable(void)
{
	if (Programmer_IsBusy() || JLink_IsRunning())
	{
		CommPort_Write_Buffer("FAIL Busy\n");
		return false;
	}
	if (SystemClock_GetMode() == SYSTEM_CLOCK_MODE_100KHZ)
	{
		CommPort_Write_Buffer("FAIL Halt CPU first\n");
		return false;
	}
	return true;
}

void WriteData(uint8_t value)
{
    PORTA.OUTTGL = (PORTA.OUT ^ value) & 0x0F;   // flip only PA0-3 that differ
    PORTD.OUTTGL = (PORTD.OUT ^ value) & 0xF0;   // flip only PD4-7 that differ
}

int ReadData()
{
	// VPORT reads compile to single-cycle IN instructions.
	return ((VPORTA.IN & 0x0F) | (VPORTD.IN & 0xF0));
}

// Expected Command is:

// Page Address Data[16] Bytes

bool ParseHexArgument(char **cursor, unsigned int *value)
{
	char *end;
	unsigned long parsed;
	char *Buffer = cursor == NULL ? NULL : *cursor;
	if (Buffer == NULL || value == NULL) return false;
	while (isspace((unsigned char)*Buffer)) Buffer++;
	if (*Buffer == 0) return false;
	parsed = strtoul(Buffer, &end, 16);
	if (end == Buffer || parsed > 0xFFFFUL || (*end != 0 && !isspace((unsigned char)*end))) return false;
	*value = (unsigned int)parsed;
	while (isspace((unsigned char)*end)) end++;
	*cursor = end;
	return true;
}

void ParseCommandString(char *cmd, enum PROGRAMMINGMODE mode)
{
	char *buf = cmd;
	unsigned int value;
	uint16_t address;
	uint8_t size = 0;
	if (!Programmer_CheckBusAvailable()) return;
	if (mode == PROGRAMMINGMODE_ERASESECTOR)
	{
		// 4 KB sectors; the CPU's $8000-$FFFF ROM window holds sectors 0-7.
		if (!ParseHexArgument(&buf, &value) || *buf != 0 || value > 7) goto invalid;
		CmdBlock.Page = value;
	}
	else
	{
		if (!ParseHexArgument(&buf, &value)) goto invalid;
		address = (uint16_t)value;
		if (*buf == 0) goto invalid;
		if (mode == PROGRAMMINGMODE_READBUFFER)
		{
			if (!ParseHexArgument(&buf, &value) || *buf != 0 || value == 0 || value > MAXDATASIZE ||
				(uint32_t)address + value > 0x10000UL) goto invalid;
			size = (uint8_t)value;
		}
		else
		{
				do {
				if (size == MAXDATASIZE) goto invalid;
				if (!ParseHexArgument(&buf, &value)) goto invalid;
				if (value > 0xFF) goto invalid;
				CmdBlock.Data[size++] = (uint8_t)value;
			} while (*buf != 0);
			if ((uint32_t)address + size > 0x10000UL) goto invalid;
		}
		CmdBlock.Address = address;
		CmdBlock.size = size;
	}
	ProgrammingModeStateMachine = mode;
	CmdBlock.StateMachine = PROGRAMMINGSTATES_INITIALIZE;
	return;
invalid:
	CommPort_Write_Buffer("FAIL Invalid arguments\n");
}

void ReadBuffer_Cmd(char *cmd)
{
	ParseCommandString(cmd, PROGRAMMINGMODE_READBUFFER);
}

void WriteBuffer_Cmd(char *cmd)
{
	ParseCommandString(cmd, PROGRAMMINGMODE_WRITEBUFFER);
}

void EraseSector_Cmd(char *cmd)
{
	ParseCommandString(cmd, PROGRAMMINGMODE_ERASESECTOR);
}

void ErasePart_Cmd(char *cmd)
{
	if (!Programmer_CheckBusAvailable()) return;
	CmdBlock.StateMachine = PROGRAMMINGSTATES_INITIALIZE;
	ProgrammingModeStateMachine = PROGRAMMINGMODE_ERASEPART;
}

void WriteProgramByte(uint16_t address, uint8_t value)
{
	// Keep the memories deselected while changing the address and data buses.
	// Then use the JLINK-controlled chip-select edge to complete the flash write.
	Write_JLink_Mode_LOW;
	Write_RWB_HIGH;
	SetDataMode(DATAMODES_WRITE);
	WriteAddress(address);
	WriteData(value);
	Write_RWB_LOW;
	Write_JLink_Mode_HIGH;
	StrobeDelay();
	Write_JLink_Mode_LOW;
	Write_RWB_HIGH;
}

uint8_t ReadProgramByteData()
{
	uint8_t results;

	SetDataMode(DATAMODES_READ);
	Write_RWB_HIGH;
	Write_JLink_Mode_HIGH;
	// Wait for CPLD decode + memory CE/OE access time (55-70 ns parts), or for
	// a polled I/O device to drive the bus, plus the AVR input synchronizer.
	StrobeDelay();
	results = ReadData();
	Write_JLink_Mode_LOW;
	// A polled I/O device keeps driving D0-D3 until it sees its CS go high;
	// let it release before the data bus is used for the next address.
	if (LatchedAddressIsIO())
		_delay_us(IO_RELEASE_US);
	return results;
}

uint8_t ReadProgramByte(uint16_t address)
{
	// Keep memory outputs off while the shared data bus carries the address.
	Write_JLink_Mode_LOW;
	Write_RWB_HIGH;
	SetDataMode(DATAMODES_WRITE);
#if 0	
	WritePage(CmdBlock.Page);
#endif	
	WriteAddress(address);
	return ReadProgramByteData();
}

void Programmer_ReadBuffer_Monitor()
{
	switch(CmdBlock.StateMachine)
	{
		case PROGRAMMINGSTATES_INITIALIZE:
			ClearCmdBlockBuffer();
			EnterProgrammingMode();
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUEST;
			CmdBlock.index = 0;
			break;
		case PROGRAMMINGSTATES_PROCESSREQUEST:
			CmdBlock.Data[CmdBlock.index] = ReadProgramByte(CmdBlock.Address + CmdBlock.index);
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUESTWAIT;
			break;
		case PROGRAMMINGSTATES_PROCESSREQUESTWAIT:
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUEST;
			CmdBlock.index++;
			if(CmdBlock.index == CmdBlock.size)
			{
				CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
				programmedResponse = PROGRAMMED_SENDBUFFER;
			}
			break;
		case PROGRAMMINGSTATES_COMPLETE:
			ExitProgrammingMode();
			ProgrammingModeStateMachine = PROGRAMMINGMODE_SENDRESPONSE;
			CmdBlock.StateMachine = PROGRAMMINGSTATES_INITIALIZE;
			break;
	}
}

void Programmer_WriteBuffer_Monitor()
{
	enum SST39SF040_STATUS status;

	switch(CmdBlock.StateMachine)
	{
		case PROGRAMMINGSTATES_INITIALIZE:
			EnterProgrammingMode();
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUEST;
			CmdBlock.index = 0;
			break;
		case PROGRAMMINGSTATES_PROCESSREQUEST:
			// For some reason the Start up code for the W65C02 project thinks
			// it needs to program a memory location with a value. not sure why. 
			// For this reason we are going to allow this memory location to be written.
			// Maybe it has something to do with debugging. My guess there is something I've missed 
			// or added when I modified the .asm file.
			// 
			if((uint16_t)(CmdBlock.Address + CmdBlock.index) < ROMSTARTADDRESS)
			{
				WriteProgramByte(CmdBlock.Address + CmdBlock.index, CmdBlock.Data[CmdBlock.index]);
				CmdBlock.index++;
				if (CmdBlock.index == CmdBlock.size)
				{
					CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
					programmedResponse = PROGRAMMED_RESPONSE_OK;
				}
			}
			else
			{		
				SST39SF040_EnableByteProgramming();
				WriteProgramByte(CmdBlock.Address + CmdBlock.index, CmdBlock.Data[CmdBlock.index]);
				CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUESTWAIT;
			}
			break;
		case PROGRAMMINGSTATES_PROCESSREQUESTWAIT:
			status = SST39SF040_Status_Complete(true, CmdBlock.Data[CmdBlock.index]);
			if(status == SST39SF040_STATUS_PASSED)
			{
				CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUEST;
				CmdBlock.index++;
				if(CmdBlock.index == CmdBlock.size)
				{
					CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
					programmedResponse = PROGRAMMED_RESPONSE_OK;
				}
			}else if(status == SST39SF040_STATUS_FAILED)
			{
				CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
				programmedResponse = PROGRAMMED_RESPONSE_WRITEFAILED;
			}
			break;
		case PROGRAMMINGSTATES_COMPLETE:
			ExitProgrammingMode();			
			CmdBlock.StateMachine = PROGRAMMINGSTATES_INITIALIZE;
			ProgrammingModeStateMachine = PROGRAMMINGMODE_SENDRESPONSE;
			break;
	}
}

void Programmer_EraseSector_Monitor()
{
	enum SST39SF040_STATUS status;

	switch(CmdBlock.StateMachine)
	{
		case PROGRAMMINGSTATES_INITIALIZE:
			EnterProgrammingMode();
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUEST;
			break;
		case PROGRAMMINGSTATES_PROCESSREQUEST:
			SST39SF040_Erase_Sector(CmdBlock.Page);
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUESTWAIT;
			break;
		case PROGRAMMINGSTATES_PROCESSREQUESTWAIT:
			status = SST39SF040_Status_Complete(false, 0);
			if(status == SST39SF040_STATUS_PASSED)
			{
				CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
				programmedResponse = PROGRAMMED_RESPONSE_OK;
			}
			else if(status == SST39SF040_STATUS_FAILED)
			{
				CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
				programmedResponse = PROGRAMMED_RESPONSE_WRITEFAILED;
			}
			break;
		case PROGRAMMINGSTATES_COMPLETE:
			ExitProgrammingMode();
			CmdBlock.StateMachine = PROGRAMMINGSTATES_INITIALIZE;
			ProgrammingModeStateMachine = PROGRAMMINGMODE_SENDRESPONSE;
			break;
	}
}

void Programmer_ErasePart_Monitor()
{
	enum SST39SF040_STATUS status;
	switch(CmdBlock.StateMachine)
	{
		case PROGRAMMINGSTATES_INITIALIZE:
			EnterProgrammingMode();
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUEST;
			break;
		case PROGRAMMINGSTATES_PROCESSREQUEST:
			SST39SF040_Erase_Chip();
			CmdBlock.StateMachine = PROGRAMMINGSTATES_PROCESSREQUESTWAIT;
			break;
		case PROGRAMMINGSTATES_PROCESSREQUESTWAIT:
			status = SST39SF040_Status_Complete(false, 0);
			if(status == SST39SF040_STATUS_PASSED)
			{
				CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
				programmedResponse = PROGRAMMED_RESPONSE_OK;
			}
			else if(status == SST39SF040_STATUS_FAILED)
			{
				CmdBlock.StateMachine = PROGRAMMINGSTATES_COMPLETE;
				programmedResponse = PROGRAMMED_RESPONSE_WRITEFAILED;
			}
			break;
		case PROGRAMMINGSTATES_COMPLETE:
			ExitProgrammingMode();
			CmdBlock.StateMachine = PROGRAMMINGSTATES_INITIALIZE;
			ProgrammingModeStateMachine = PROGRAMMINGMODE_SENDRESPONSE;
			break;
	}
}

void Programmer_Monitor()
{
	int len = 0;
	char *buf;
	switch(ProgrammingModeStateMachine)
	{
		case PROGRAMMINGMODE_IDLE:
			break;	
		case PROGRAMMINGMODE_READBUFFER:
			Programmer_ReadBuffer_Monitor();
			break;
		case PROGRAMMINGMODE_WRITEBUFFER:
			Programmer_WriteBuffer_Monitor();
			break;
		case PROGRAMMINGMODE_ERASESECTOR:
			Programmer_EraseSector_Monitor();
			break;
		case PROGRAMMINGMODE_ERASEPART:
			Programmer_ErasePart_Monitor();
			break;
		case PROGRAMMINGMODE_SENDRESPONSE:
			switch(programmedResponse)
			{
				case PROGRAMMED_RESPONSE_NONE:
					break;
				case PROGRAMMED_RESPONSE_OK:
					CommPort_Write_Buffer("\n");
					break;
				case PROGRAMMED_RESPONSE_WRITEFAILED:
					CommPort_Write_Buffer("FAIL Write buffer\n");
					break;
				case PROGRAMMED_SENDBUFFER:
					buf = Get_Send_BufferPtr();					
					for(int i = 0; i < CmdBlock.size; i++)
					{
						len = sprintf(buf,"%02X ", CmdBlock.Data[i]);
						buf += len;
					}
					len = sprintf(buf,"\n");
					CommPort_Write_Buffer(Get_Send_BufferPtr());
					Reset_Send_CommBuffer();
					break;
			}
			ProgrammingModeStateMachine = PROGRAMMINGMODE_IDLE;
		break;
	}
}

void SetInternal_Page(int value)
{
	CmdBlock.Page = value;
}

void SetInternal_Address(uint16_t value)
{
	CmdBlock.Address = value;
}

void SetInternal_BreakPoint(uint16_t value)
{
	CmdBlock.BreakPoint_Address = value;
}
