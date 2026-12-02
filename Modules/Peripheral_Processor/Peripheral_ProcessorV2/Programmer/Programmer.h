/*
* Programmer.h
*
* Created: 8/20/2024 6:04:39 AM
*  Author: TERRY SCHEVKER
*/

#pragma once

#include "../Hardware/Hardware.h"

#define MAXDATASIZE 64
#define ROMSTARTADDRESS 0x8000

enum PROGRAMMINGMODE {
	PROGRAMMINGMODE_IDLE,
	PROGRAMMINGMODE_READBUFFER,
	PROGRAMMINGMODE_WRITEBUFFER,
	PROGRAMMINGMODE_ERASESECTOR,
	PROGRAMMINGMODE_ERASEPART,
	PROGRAMMINGMODE_SENDRESPONSE
};

enum PROGRAMMINGSTATES
{
	PROGRAMMINGSTATES_INITIALIZE,
	PROGRAMMINGSTATES_PROCESSREQUEST,
	PROGRAMMINGSTATES_PROCESSREQUESTWAIT,
	PROGRAMMINGSTATES_COMPLETE
};

enum PROGRAMMED_RESPONSE{
	PROGRAMMED_RESPONSE_NONE,
	PROGRAMMED_RESPONSE_OK,
	PROGRAMMED_RESPONSE_WRITEFAILED,
	PROGRAMMED_SENDBUFFER
};

struct structCmdBlock
{
	uint8_t index;
	uint8_t size;
	enum PROGRAMMINGSTATES StateMachine;
	uint8_t Page;
	uint16_t Address;
	uint8_t Data[MAXDATASIZE];
	uint16_t BreakPoint_Address;
};

void WriteProgramByte(uint16_t address, uint8_t value);
uint8_t ReadProgramByteData();
uint8_t ReadProgramByte(uint16_t address);
void WriteAddress(uint16_t value);
void WriteData(uint8_t value);
int ReadAddress();
int ReadData();
void SetInternal_Page(int value);
void SetInternal_Address(uint16_t value);
void SetInternal_BreakPoint(uint16_t value);
void EnterProgrammingMode();
void ClearCmdBlockBuffer();
void ExitProgrammingMode();
void HostReset();

void ParseCommandString(char *cmd, enum PROGRAMMINGMODE mode);
bool ParseHexArgument(char **cursor, unsigned int *value);
void Programmer_Initialize();
void Programmer_Monitor();
bool Programmer_IsBusy(void);
bool Programmer_CheckBusAvailable(void);
void Programmer_ReadBuffer_Monitor();
void Programmer_WriteBuffer_Monitor();
void Programmer_EraseSector_Monitor();
void Programmer_ErasePart_Monitor();

void ClockGenerate(uint8_t value);
