/*
 * Commands.c
 *
 * Created: 07/05/2026 1:22:43 PM
 *  Author: terry
 */ 
#include "../Communications/CommPort.h"
#include "../Commands/Commands.h"
#include "../Programmer/Programmer.h"
#include "../SST39SF040/SST39SF040.h"
#include "../JLInk/JLink.h"

void HostReset_Cmd(char *cmd)
{
	if (Programmer_IsBusy())
	{
		CommPort_Write_Buffer("FAIL Busy\n");
		return;
	}
	JLink_ResetState();
	HostReset();
	CommPort_Write_Buffer("\n");
}

void ChipID_Cmd(char *cmd)
{
	if (!Programmer_CheckBusAvailable()) return;
	Reset_Send_CommBuffer();
	sprintf(Get_Send_BufferPtr(),"Chip ID: %d\n", SST39SF040_GetChipID());
	CommPort_Write_Buffer(Get_Send_BufferPtr());
}

void PartType_Cmd(char *cmd)
{
	if (!Programmer_CheckBusAvailable()) return;
	Reset_Send_CommBuffer();
	sprintf(Get_Send_BufferPtr(),"Manufacture ID: %d\n", SST39SF040_GetManufactureID());
	CommPort_Write_Buffer(Get_Send_BufferPtr());
}

void GetDeviceType_Cmd(char *cmd)
{
	CommPort_Write_Buffer("Programmer\n");
}

void GetVersion_Cmd(char *cmd)
{
	CommPort_Write_Buffer("v1.0\n");
}

void Program_Mode_Cmd(char *cmd)
{
	CommPort_Write_Buffer("FAIL Use memory commands\n");
}

void PageRegister_Cmd(char *cmd)
{
	char *buf = cmd;
	unsigned int value;
	if (!ParseHexArgument(&buf, &value) || *buf != 0 || value > 15)
	{
		CommPort_Write_Buffer("FAIL Invalid page\n");
		return;
	}
	if (!Programmer_CheckBusAvailable()) return;
	// Latch the page into the CPU board's Page Controller (needs CPLD Rev 06 or later).
	Write_Page_Command((uint8_t)value);
	SetInternal_Page(value);
	CommPort_Write_Buffer("\n");
}

void Step_Cmd(char *cmd)
{
	if (SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG)
		CommPort_Write_Buffer("FAIL Debug clock mode required\n");
	else if (JLink_IsRunning() || JLink_RegistersCaptured() || Programmer_IsBusy())
		CommPort_Write_Buffer("FAIL CPU running\n");
	else if (!JLink_Step())
		CommPort_Write_Buffer("FAIL SYNC timeout\n");
	else
		CommPort_Write_Buffer("\n");
}

void Continue_Cmd(char *cmd)
{
	if (SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG)
	{
		CommPort_Write_Buffer("FAIL Debug clock mode required\n");
		return;
	}
	if (JLink_RegistersCaptured() || Programmer_IsBusy())
	{
		CommPort_Write_Buffer("FAIL CPU unavailable\n");
		return;
	}
	JLink_Continue();
	CommPort_Write_Buffer("\n");
}

void Halt_Cmd(char *cmd)
{
	if (SystemClock_GetMode() == SYSTEM_CLOCK_MODE_CPU)
	{
		JLink_Halt();
		CommPort_Write_Buffer("FAIL CPU clock is external\n");
		return;
	}
	JLink_Halt();
	if (SystemClock_GetMode() == SYSTEM_CLOCK_MODE_100KHZ)
		SystemClock_SetMode(SYSTEM_CLOCK_MODE_DEBUG);
	CommPort_Write_Buffer("\n");
}

void SetBreakPoint_Cmd(char *cmd)
{
	char *buf = cmd;
	unsigned int value;
	if (strcmp(buf, "NONE") == 0)
	{
		JLink_SetBreakpoint(false, 0);
		CommPort_Write_Buffer("\n");
		return;
	}
	if (!ParseHexArgument(&buf, &value) || *buf != 0)
	{
		CommPort_Write_Buffer("FAIL Invalid breakpoint\n");
		return;
	}
	JLink_SetBreakpoint(true, (uint16_t)value);
	CommPort_Write_Buffer("\n");
}

void DebugStatus_Cmd(char *cmd)
{
	char *buf = Get_Send_BufferPtr();
	const char *state = JLink_IsRunning() ? "RUN" : (JLink_BreakpointHit() ? "BREAK" : "HALT");
	if (JLink_HasAddress())
		sprintf(buf, "%s %04X\n", state, JLink_LastAddress());
	else
		sprintf(buf, "%s ????\n", state);
	CommPort_Write_Buffer(buf);
}


void ReadRegister_Cmd(char *cmd)
{
	if (SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG)
	{
		CommPort_Write_Buffer("FAIL Debug clock mode required\n");
		return;
	}
	if (!JLink_CaptureRegisters())
	{
		CommPort_Write_Buffer("FAIL NMI monitor unavailable or timed out\n");
		return;
	}
	EnterProgrammingMode();
	uint8_t ZpA         =  ReadProgramByte(0x00F0);
	uint8_t ZpX         =  ReadProgramByte(0x00F1);
	uint8_t ZpY         =  ReadProgramByte(0x00F2);
	uint8_t ZpSavedSp   =  ReadProgramByte(0x00F3);
	uint8_t ZpResumeFlag=  ReadProgramByte(0x00F4);
	ExitProgrammingMode();
	char * buf = Get_Send_BufferPtr();
	sprintf(buf,"%02X %02X %02X %02X %02X\n", ZpA, ZpX, ZpY, ZpSavedSp, ZpResumeFlag);
	CommPort_Write_Buffer(buf);
}

void ClockPulses_Cmd(char *cmd)
{
	char *buf = cmd;
	unsigned int value;
	if (SystemClock_GetMode() != SYSTEM_CLOCK_MODE_DEBUG || !ParseHexArgument(&buf, &value) || *buf != 0 || value == 0 || value > 255 || JLink_IsRunning() || JLink_RegistersCaptured() || Programmer_IsBusy())
	{
		CommPort_Write_Buffer("FAIL Invalid clock request\n");
		return;
	}
	ClockGenerate((uint8_t)value);
	CommPort_Write_Buffer("\n");
}

void SystemClockMode_Cmd(char *cmd)
{
	enum SYSTEM_CLOCK_MODE mode;
	if (Programmer_IsBusy() || JLink_RegistersCaptured())
	{
		CommPort_Write_Buffer("FAIL Busy\n");
		return;
	}

	if (strcmp(cmd, "DEBUG") == 0)
		mode = SYSTEM_CLOCK_MODE_DEBUG;
	else if (strcmp(cmd, "100KHZ") == 0)
		mode = SYSTEM_CLOCK_MODE_100KHZ;
	else if (strcmp(cmd, "CPU") == 0)
		mode = SYSTEM_CLOCK_MODE_CPU;
	else
	{
		CommPort_Write_Buffer("FAIL Use DEBUG, 100KHZ, or CPU\n");
		return;
	}

	JLink_Halt();
	if (!SystemClock_SetMode(mode))
	{
		CommPort_Write_Buffer("FAIL External clock active or line high; remove CPU board clock jumper\n");
		return;
	}
	CommPort_Write_Buffer("\n");
}

void ReadByte_Cmd(char *cmd)
{
	char *buf = cmd;
	uint8_t byte;
	unsigned int value;
	if (!ParseHexArgument(&buf, &value) || *buf != 0)
	{
		CommPort_Write_Buffer("FAIL Invalid address\n");
		return;
	}
	if (!Programmer_CheckBusAvailable()) return;
	EnterProgrammingMode();
	byte = ReadProgramByte((uint16_t)value);
	ExitProgrammingMode();
	buf = Get_Send_BufferPtr();
	sprintf(buf,"%02X\n", byte);
	CommPort_Write_Buffer(buf);
}

void WriteByte_Cmd(char *cmd)
{
	char *buf = cmd;
	uint16_t Address;
	unsigned int value;
	enum SST39SF040_STATUS status = SST39SF040_STATUS_PASSED;
	if (!ParseHexArgument(&buf, &value)) goto invalid;
	Address = (uint16_t)value;
	if (!ParseHexArgument(&buf, &value) || *buf != 0 || value > 0xFF) goto invalid;
	if (!Programmer_CheckBusAvailable()) return;
	EnterProgrammingMode();
	if (Address >= ROMSTARTADDRESS) SST39SF040_EnableByteProgramming();
	WriteProgramByte(Address, (uint8_t)value);
	if (Address >= ROMSTARTADDRESS)
	{
		do {
			status = SST39SF040_Status_Complete(true, (uint8_t)value);
		} while (status != SST39SF040_STATUS_PASSED && status != SST39SF040_STATUS_FAILED);
	}
	ExitProgrammingMode();
	if (status == SST39SF040_STATUS_FAILED)
	{
		CommPort_Write_Buffer("FAIL ROM write\n");
		return;
	}
	if (Address == 0x00F4 && value != 0 && JLink_RegistersCaptured() && !JLink_ResumeRegisters())
	{
		CommPort_Write_Buffer("FAIL NMI resume timeout\n");
		return;
	}
	CommPort_Write_Buffer("\n");
	return;
invalid:
	CommPort_Write_Buffer("FAIL Invalid arguments\n");
}
