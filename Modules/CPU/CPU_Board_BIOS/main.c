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
    Initialize_DeviceDriver();
	Initialize_CommDriver();
	Initialize_IRQ();
	

    while (1) {
        Process_Drivers();
    }
}

