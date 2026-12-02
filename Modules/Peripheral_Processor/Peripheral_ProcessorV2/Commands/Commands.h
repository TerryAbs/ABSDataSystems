/*
 * Commands.h
 *
 * Created: 07/05/2026 1:22:53 PM
 *  Author: terry
 */ 


#pragma once

void GetDeviceType_Cmd(char *cmd);
void GetVersion_Cmd(char *cmd);
void ReadBuffer_Cmd(char *cmd);
void WriteBuffer_Cmd(char *cmd);
void EraseSector_Cmd(char *cmd);
void ErasePart_Cmd(char *cmd);
void HostReset_Cmd(char *cmd);
void ChipID_Cmd(char *cmd);
void PartType_Cmd(char *cmd);
void Program_Mode_Cmd(char *cmd);
void PageRegister_Cmd(char *cmd);
void ClockPulses_Cmd(char *cmd);
void ReadByte_Cmd(char *cmd);
void WriteByte_Cmd(char *cmd);
void Step_Cmd(char *cmd);
void Continue_Cmd(char *cmd);
void Halt_Cmd(char *cmd);
void SetBreakPoint_Cmd(char *cmd);
void ReadRegister_Cmd(char *cmd);
void DebugStatus_Cmd(char *cmd);
void SystemClockMode_Cmd(char *cmd);

