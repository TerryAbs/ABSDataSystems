/*
* SST39SF040.c
*
* Created: 9/5/2024 10:26:59 AM
*  Author: TERRY SCHEVKER
*/

#include "SST39SF040.h"
#include "../../Library/Delay/Delay.h"
#include "Programmer/Programmer.h"
#include <compiler.h>

enum SST39SF040_STATUS SST39SF040_STATUS_StateMachine = SST39SF040_STATUS_INITIALIZE;
void SST39SF040_Erase_Sector(uint8_t sector)
{
    // 4 KB sectors inside the 32 KB CPU ROM window: only sectors 0-7 exist here.
    // (A plain 'sector << 12' is a 16-bit int shift; sectors 8-15 overflowed
    // and wrapped the final command byte into RAM.)
    uint16_t address = (uint16_t)(sector & 0x07) << 12;
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xAA);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x2AAA, 0x55);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0x80);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xAA);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x2AAA, 0x55);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + address, 0x30);
    SST39SF040_EnableStatus_Checking();
}

void SST39SF040_Erase_Chip()
{
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xAA);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x2AAA, 0x55);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0x80);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xAA);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x2AAA, 0x55);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0x10);
    SST39SF040_EnableStatus_Checking();
}

void SST39SF040_EnableByteProgramming()
{

    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xAA);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x2AAA, 0x55);
    WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xA0);
    SST39SF040_EnableStatus_Checking();
}

void SST39SF040_EnableStatus_Checking()
{
    SST39SF040_STATUS_StateMachine = SST39SF040_STATUS_INITIALIZE;
}

static uint32_t timer = 0;
/*
	Toggle-bit (DQ6) completion check, one poll per call.
	While an internal program/erase runs, DQ6 toggles on every read. When two
	consecutive reads agree the operation is finished; the byte is then checked
	against the expected value (the written byte, or 0xFF after an erase) so a
	failed operation reports FAILED instead of PASSED.
	The address of the last command is still latched, so no address is resent.
*/
enum SST39SF040_STATUS SST39SF040_Status_Complete(bool writeMode, uint8_t value)
{
    uint8_t first;
    uint8_t second;
    uint8_t expected = writeMode ? value : 0xFF;

    switch (SST39SF040_STATUS_StateMachine) {
    case SST39SF040_STATUS_INITIALIZE:
        timer = 0;
        SST39SF040_STATUS_StateMachine = SST39SF040_STATUS_PROCESSING_DQ6;
        // fall through
    case SST39SF040_STATUS_PROCESSING_DQ7:
    case SST39SF040_STATUS_PROCESSING_DQ6:
        first = ReadProgramByteData();
        second = ReadProgramByteData();
        if (((first ^ second) & 0x40) == 0 && second == expected)
        {
            SST39SF040_STATUS_StateMachine = SST39SF040_STATUS_PASSED;
        }
        else if (++timer >= SST39SF040_STATUS_TIMEOUT)
        {
            SST39SF040_STATUS_StateMachine = SST39SF040_STATUS_FAILED;
        }
        else
        {
            _delay_us(SST39SF040_POLL_US);
        }
        break;
    case SST39SF040_STATUS_PASSED:
    case SST39SF040_STATUS_FAILED:
        break;
    }
    return SST39SF040_STATUS_StateMachine;
}

uint8_t SST39SF040_GetChipInfo(uint32_t address)
{
    uint8_t results = 0;
	EnterProgrammingMode();
    // Send commands to place ROM into Read ID Mode
	
	WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xAA);
	WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x2AAA, 0x55);
	WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0x90);
    // Set up read address
	results = ReadProgramByte(SST39SF040_BASE_ADDRESS + address);

    // Exit ROM into Read ID Mode
	WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xAA);
	WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x2AAA, 0x55);
	WriteProgramByte(SST39SF040_BASE_ADDRESS + 0x5555, 0xF0);
	ExitProgrammingMode();
    return results;
}

uint8_t SST39SF040_GetManufactureID()
{
	return SST39SF040_GetChipInfo(0x0000);
}

uint8_t SST39SF040_GetChipID()
{
    return SST39SF040_GetChipInfo(0x0001);
}
