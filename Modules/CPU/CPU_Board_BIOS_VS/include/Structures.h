#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "Data_Types.h"

#define NAME_SIZE   25
#define BUFFER_SIZE 200

typedef void (*CallbackDriverPtr) (struct structDriver* Drivers);

struct structBuffer
{
    int index;
    uchar Buffer[BUFFER_SIZE + 1];
    char bufferSize;
    char LastValue;
    enum COMMSTATUS Status;
    enum WRITE_MONITOR_STATES Write_States;
    enum READ_MONITOR_STATES Read_States;

    int Wait_timeout;
    enum WAIT_COMMON_STATES Wait_States;
};


struct structDriver
{   
    enum DEVICE_DRIVER_TYPES Drive_ID;
    uchar *ptrPort;
    struct structBuffer Read_Buffer;
    struct structBuffer Write_Buffer;
    enum COMDRIVESTATES ComStates;
    CallbackDriverPtr StateMachineWithPointer;
};

struct structDriverList
{
    const char *name;
    int size;
    enum DEVICE_DRIVER_TYPES Drive_ID;
    CallbackDriverPtr StateMachineWithPointer;
};

#endif
