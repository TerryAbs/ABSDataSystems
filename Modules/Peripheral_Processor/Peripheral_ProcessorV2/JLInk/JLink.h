/*
 * JLink.h
 *
 * Created: 06/13/2026 1:27:45 PM
 *  Author: terry
 */ 


#pragma once
#include "../Hardware/Hardware.h"

void JLink_Initialize();
void ClockGenerate(uint8_t value);
void JLink_Halt(void);
void JLink_Continue(void);
bool JLink_IsRunning(void);
bool JLink_BreakpointHit(void);
bool JLink_Step(void);
void JLink_Monitor(void);
void JLink_SetBreakpoint(bool enabled, uint16_t address);
bool JLink_HasAddress(void);
uint16_t JLink_LastAddress(void);
void JLink_ResetState(void);
bool JLink_CaptureRegisters(void);
bool JLink_RegistersCaptured(void);
bool JLink_ResumeRegisters(void);
