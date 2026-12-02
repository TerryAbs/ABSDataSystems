/*
 * Hardware.h
 *
 * Created: 06/13/2026 1:31:11 PM
 *  Author: terry
 */ 

/* This is the master location where all the I/O Pins 
	are created and names.
*/

#pragma once

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <compiler.h>

#define PA7	0x80
#define PA6	0x40
#define PA5	0x20
#define PA4	0x10
#define PA3	0x08
#define PA2	0x04
#define PA1	0x02
#define PA0	0x01

#define PC3	0x08
#define PC2	0x04
/* 
	PC1 and PC0
	Are used for the Serial port
*/

#define PD7 0x80
#define PD6 0x40
#define PD5	0x20
#define PD4	0x10
#define PD3	0x08
#define PD2	0x04
#define PD1	0x02

/*
	PF7 and PF6
	Are not used
*/

#define PF5	0x20
#define PF4	0x10
#define PF3	0x08
#define PF2	0x04
#define PF1	0x02
#define PF0	0x01


#define DATA_D7			PD7
#define DATA_D6			PD6
#define DATA_D5			PD5
#define DATA_D4			PD4
#define DATA_D3			PA3
#define DATA_D2			PA2
#define DATA_D1			PA1
#define DATA_D0			PA0

#define LOW_ADDRESS_CLK		PA4
#define HIGH_ADDRESS_CLK	PA5
#define LATCH_CLR			PA6
#define TLA_CLK				PA7
#define PAGE_REGISTER		PF5
#define SYNC				PF4
#define NMIB				PF3
#define PGM_MODE			PF2
#define n_HOST_RESET		PF1
#define N_BOE				PF0

#define RWB					PD3
#define SYSTEMCLOCK			PD2
#define JLINK_MODE			PD1

#define ADDRESS_READ_LOW	PC2
#define ADDRESS_READ_HIGH	PC3

enum DATAMODES{
	DATAMODES_OFFLINE,
	DATAMODES_READ,
	DATAMODES_WRITE
};

enum SYSTEM_CLOCK_MODE{
	SYSTEM_CLOCK_MODE_DEBUG,
	SYSTEM_CLOCK_MODE_100KHZ,
	SYSTEM_CLOCK_MODE_CPU
};

void Hardware_Initialize();
void SetDataMode(enum DATAMODES mode);
void Write_Page_Command(uint8_t value);
void ResetCPU();
void SystemClock(uint8_t value);
bool SystemClock_SetMode(enum SYSTEM_CLOCK_MODE mode);
enum SYSTEM_CLOCK_MODE SystemClock_GetMode(void);

#define Write_SystemClock_HIGH	PORTD.OUTSET = SYSTEMCLOCK
#define Write_SystemClock_LOW	PORTD.OUTCLR = SYSTEMCLOCK
#define Write_JLink_Mode_HIGH	PORTD.OUTSET = JLINK_MODE
#define Write_JLink_Mode_LOW	PORTD.OUTCLR = JLINK_MODE
// HostReset# is shared with the CPU board's reset button (POW_Reset) and has a
// 10k pull-up (R2). Drive it open-drain: pull low to assert, float to release,
// so pressing the button never shorts a pin that is driving high.
#define Write_Host_Reset_HIGH	PORTF.DIRCLR = n_HOST_RESET
#define Write_Host_Reset_LOW	do { PORTF.OUTCLR = n_HOST_RESET; PORTF.DIRSET = n_HOST_RESET; } while (0)
#define Write_BOE_HIGH			PORTF.OUTSET = N_BOE
#define Write_BOE_LOW			PORTF.OUTCLR = N_BOE
// RWB is wired directly to the W65C02 RWB pin on the CPU board. Only drive it
// while PGM_Mode is low (CPU BE low, CPU RWB high impedance). Write_RWB_HIGH/LOW
// only change the output latch; RWB_Drive/RWB_Release change ownership.
#define Write_RWB_HIGH			PORTD.OUTSET = RWB
#define Write_RWB_LOW			PORTD.OUTCLR = RWB
#define RWB_Drive()				do { PORTD.OUTSET = RWB; PORTD.DIRSET = RWB; } while (0)
#define RWB_Release()			PORTD.DIRCLR = RWB
#define Low_Address_Clock_HIGH	PORTA.OUTSET = LOW_ADDRESS_CLK
#define Low_Address_Clock_LOW	PORTA.OUTCLR = LOW_ADDRESS_CLK
#define High_Address_Clock_HIGH	PORTA.OUTSET = HIGH_ADDRESS_CLK
#define High_Address_Clock_LOW	PORTA.OUTCLR = HIGH_ADDRESS_CLK
#define WriteLATCH_HIGH			PORTA.OUTSET = LATCH_CLR
#define WriteLATCH_LOW			PORTA.OUTCLR = LATCH_CLR
#define Write_TLA_Clock_HIGH	PORTA.OUTSET = TLA_CLK
#define Write_TLA_Clock_LOW		PORTA.OUTCLR = TLA_CLK
#define Write_Page_Register_HIGH	PORTF.OUTSET = PAGE_REGISTER
#define Write_Page_Register_LOW		PORTF.OUTCLR = PAGE_REGISTER
// I added these controls lines for a specific function and now I'm not sure they
// are need due to the way I implemented the JLink signal.
// For now, I'm setting them High.

#define Write_NMIB_HIGH				PORTF.OUTSET = NMIB
#define Write_NMIB_LOW				PORTF.OUTCLR = NMIB
#define Write_PGM_MODE_HIGH			PORTF.OUTSET = PGM_MODE
#define Write_PGM_MODE_LOW			PORTF.OUTCLR = PGM_MODE
#define Read_Address_Low_HIGH		PORTC.OUTSET = ADDRESS_READ_LOW
#define Read_Address_Low_LOW		PORTC.OUTCLR = ADDRESS_READ_LOW
#define Read_Address_High_HIGH		PORTC.OUTSET = ADDRESS_READ_HIGH
#define Read_Address_High_LOW		PORTC.OUTCLR = ADDRESS_READ_HIGH

