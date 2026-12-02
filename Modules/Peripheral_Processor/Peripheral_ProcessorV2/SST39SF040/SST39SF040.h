/*
 * SST39SF040.h
 *
 * Created: 9/5/2024 10:27:06 AM
 *  Author: TERRY SCHEVKER

 This part uses very command commands similar a number of ROM chips I have programmed.

 Therefore, these commands and methods might be usable by other chips.

*/ 


#pragma once
#include <avr/io.h>
#include <stdbool.h>
#include <stdint.h>

#define SST39SF040_ManufacturesID	0xBF
#define SST39SF040_CHIPID			0xB7
// Status polling: one poll every SST39SF040_POLL_US, give up after ~200 ms
// (datasheet max: byte program 20 us, sector erase 25 ms, chip erase 100 ms).
#define SST39SF040_POLL_US			10
#define SST39SF040_STATUS_TIMEOUT	(200000UL / SST39SF040_POLL_US)
#define SST39SF040_BASE_ADDRESS		0x8000	

enum SST39SF040_STATUS{
	SST39SF040_STATUS_INITIALIZE,
	SST39SF040_STATUS_PROCESSING_DQ7,
	SST39SF040_STATUS_PROCESSING_DQ6,
	SST39SF040_STATUS_PASSED,
	SST39SF040_STATUS_FAILED
};

void SST39SF040_Erase_Sector(uint8_t sector);
void SST39SF040_Erase_Chip();
void SST39SF040_EnableByteProgramming();
enum SST39SF040_STATUS SST39SF040_Status_Complete(bool writeMode, uint8_t value);
void SST39SF040_EnableStatus_Checking();
uint8_t SST39SF040_GetChipInfo(uint32_t address);
uint8_t SST39SF040_GetManufactureID();
uint8_t SST39SF040_GetChipID();
