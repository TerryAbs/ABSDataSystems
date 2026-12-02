/**
\file
\brief Peripheral Processor Module Commands List

These are the commands that are recognized by the Peripheral Processor Module.
*/

#include "CommandList.h"
#include "../Communications/CommPort.h"
#include "../../../Library//RTC/rtc.h"
#include "../Programmer/Programmer.h"
#include "../Commands/Commands.h"

#include <string.h>

struct structCommandList CommandList[] = {
	{(char *) CMD_GETDEVICETYPE, 0, GetDeviceType_Cmd},
	{(char *) CMD_GETVERSION, 0, GetVersion_Cmd},
	{(char *) CMD_READMEMORY, 0, ReadBuffer_Cmd},
	{(char *) CMD_SETPAGEREGISTER, 0, PageRegister_Cmd},
	{(char *) CMD_STEP, 0, Step_Cmd},
	{(char *) CMD_CONTINUE, 0, Continue_Cmd},
	{(char *) CMD_HALT, 0, Halt_Cmd},
	{(char *) CMD_SETBREAK, 0, SetBreakPoint_Cmd},
	{(char *) CMD_READREGISTERS, 0, ReadRegister_Cmd},
	{(char *) CMD_DEBUGSTATUS, 0, DebugStatus_Cmd},

		
	// Still to be tested or coded		
	{(char *) CMD_WRITEBUFFER, 0, WriteBuffer_Cmd},
	{(char *) CMD_ERASESECTOR, 0, EraseSector_Cmd},
	{(char *) CMD_ERASEPART, 0, ErasePart_Cmd},
	{(char *) CMD_CHIPID, 0, ChipID_Cmd},					
	{(char *) CMD_PARTTYPE, 0, PartType_Cmd},					
	{(char *) CMD_HOSTRESET, 0, HostReset_Cmd},
	{(char *) CMD_SETPRGM_MODE, 0, Program_Mode_Cmd},

	{(char *) CMD_SETCLOCKPULSES, 0, ClockPulses_Cmd},
	{(char *) CMD_SYSTEMCLOCKMODE, 0, SystemClockMode_Cmd},
	{(char *) CMD_READBYTE, 0, ReadByte_Cmd},
	{(char *) CMD_WRITEBYTE, 0, WriteByte_Cmd},
};

#define CmdListSize sizeof(CommandList)/sizeof(struct structCommandList)

void CommandList_Initialize()
{
	// Read through the list of commands and calculate the size of each command and store
	// the size in the table.

	for(int i = 0; i < CmdListSize; i++)
	{
		CommandList[i].cmdSize = strlen(CommandList[i].cmd);
	}
}

// This function Compares two string to be the exact match in size, case insensitive
bool CompareTwoString(char *buf1, char *buf2, int size)
{
	bool results = true;
	char C1;
	char C2;

	for(int i = 0; i < size; i++)
	{
		if((buf1 == NULL) || (buf2 == NULL))
		{
			results = false;
			break;
		}
		C1 = toupper(buf1[i]);
		C2 = toupper(buf2[i]);

		if(C1 != C2)
		{
			results = false;
			break;
		}
	}
	return results;
}

int GetCmdLineArg(char *buf)
{
	int results = 0;
	while(true)
	{
		if((buf[results] == 0) || (buf[results] == ' '))
		{
			break;
		}
		results++;
	}
	return results;
}

void RemoveCRLF(char *buf)
{
	for(int i = 0; i < COMMPORTBUFSIZE; i++)
	{
		if (buf[i] == 0x00)
		{
			break;
		}

		if ((buf[i] == 0x0a) || (buf[i] == 0x0d))
		{
			buf[i] = 0;
		}
	}
}

void ProcessCommand(char *buf)
{
	RemoveCRLF(buf);
	int cmdSize = GetCmdLineArg(buf);
	bool processed = false;
	
	for(int i = 0; i < CmdListSize; i++)
	{
		if(cmdSize == CommandList[i].cmdSize)
		{
			if(CompareTwoString(CommandList[i].cmd, buf, CommandList[i].cmdSize))
			{
				if(CommandList[i].func != NULL)
				{
					// Skip over the command place space
					char *args = &buf[(unsigned char)CommandList[i].cmdSize];
					while (*args == ' ') args++;
					CommandList[i].func(args);
					processed = true;
				}
				break;
			}
		}
	}
	if(!processed)
	{
		CommPort_Write_Buffer("FAIL Unknown command\n");
	}
}

void Command_Monitor()
{
	// Check the pointer to see if the value is not NULL
	// Not NULL means I have data
	// There is only one Buffer, so there is no Queuing or FIFO needed
	// The expectation is that we get a command and respond. This is way the Desktop will know that we have accepted the command.
	char *command = CommPort_ReadBuffer();
	if (command != NULL)
	{
		ProcessCommand(command);
		Reset_Rec_CommBuffer();
	}
}
