// File: Main Code block for Bios
// 11/01/2024

//
//  Vintage computer system

//#asm
//    title  "Vintage computer (c) ABS Data Systems, Inc"
//    sttl
//#endasm


#include "main.h"
#include "DeviceDriver.h"
#include "IRQHandler.h"
#include "CommDriver.h"

static const char FTDI_TEST_COMMAND[] = "WRITE CPU board serial test\r\n\r";

static void SendFTDICommand(const char *command)
{
    while (*command != 0) {
        PC_Port_0 = (uchar)*command++;

        // Each FTDI write is acknowledged through the interrupt controller.
        // PC0 is interrupt source 0, matching the physical slot address $7FF0.
        while (Read_IRQ_Value() != PORTLIST_PC_PORT_0) {
        }
    }
}

static void TestDelay(void)
{
    volatile ushort outer;
    volatile ushort inner;

    for (outer = 0; outer < 3; outer++) {
        for (inner = 0; inner < 0xFFFF; inner++) {
        }
    }
}

#ifndef _DEBUG
    extern void START(void);
#else
void START(void) 
{
}    
#endif

// ********************************************************************
//                       M A I N   P R O G R A M
// ********************************************************************

void main(void)
{
    Initialize_IRQ();

    while (1) {
        SendFTDICommand(FTDI_TEST_COMMAND);
        TestDelay();
    }
}

