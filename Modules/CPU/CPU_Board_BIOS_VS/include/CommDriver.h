#ifndef COMMDRIVER_H
#define COMMDRIVER_H

#include "Data_Types.h"
#include "Structures.h"

#define WACKWAITTIMEOUT	10000		// 100
#define EOL			0x0d

void Initialize_CommDriver();
void Generic_Read_StateMachineByPtr(struct structDriver *Drivers);
void Generic_Write_StateMachineByPtr(struct structDriver *Drivers);
void Generic_StateMachineByPtr(struct structDriver *Drivers);

bool Wait_For_Device_ACK(struct structBuffer *ptrBuffer, enum DEVICE_DRIVER_TYPES Drive_ID);
void SendToHyperTerminal(char* Buffer);
#endif