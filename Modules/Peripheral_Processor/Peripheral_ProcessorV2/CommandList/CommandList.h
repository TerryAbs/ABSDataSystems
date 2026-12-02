
/*
* CommandList.h
*
* Created: 11/21/2023 3:53:26 PM
*  Author: TERRY SCHEVKER
*/

#pragma once

#include "../../../Library/Data_Structures/Data_Structures.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <avr/io.h>
#include <port.h>
#include <ctype.h>

/**< Digital Input commands */
#define CMD_GETDEVICETYPE			"GETDEVICETYPE"				/**< Returns the name off Module*/
#define CMD_GETVERSION				"GETVERSION"				/**< Returns the Version number of the source code*/
#define CMD_READMEMORY				"READMEMORY"				/**< Reads X bytes from ROM at Specified Address*/
#define CMD_SETPAGEREGISTER			"PAGEREGISTER"				/**< Set internal Page Register for which bank of the ROM we are talking to.*/

#define CMD_STEP				    "STEP"						/**< Debugging command to 'STEP' the code  */
#define CMD_CONTINUE				"CONTINUE"					/**< Debugging command to 'CONTINUE' the code  */
#define CMD_HALT					"HALT"						/**< Debugging command to 'HALT' the code  */
#define CMD_SETBREAK				"SETBREAK"					/**< Debugging command to 'SETBREAK Point' the code  */
#define CMD_READREGISTERS			"READREGISTER"				/**< Debugging command to 'Read Registers' the code  */
#define CMD_DEBUGSTATUS             "DEBUGSTATUS"


#define CMD_WRITEBUFFER				"WRITEBUFFER"				/**< Writes 16 bytes to ROM at Specified Address*/
#define CMD_ERASESECTOR				"ERASESECTOR"				/**< Erase one 4 KB sector, 0-7, inside the CPU ROM window ($8000-$FFFF). */
#define CMD_ERASEPART				"ERASEPART"					/**< Issues the Erase entire Part Command*/
#define CMD_CHIPID					"CHIPID"					/**< Read the Chip ID.*/
#define CMD_PARTTYPE				"PARTTYPE"					/**< Read the Manufacture ID.*/
#define CMD_HOSTRESET				"HOSTRESET"					/**< Reset the CPU Board.*/

#define CMD_SETPRGM_MODE			"PRGM"						/**< Set Mode, 0 = Low, 1 = High*/
#define CMD_SETCLOCKPULSES			"CLOCKPULSES"				/**< Set Number of Clock Pulses High,Low,High -*/
#define CMD_SYSTEMCLOCKMODE			"CLOCKMODE"					/**< DEBUG, 100KHZ, or CPU clock source */
#define CMD_READBYTE				"READBYTE"					/**< Reads 1 byte Specified Address*/
#define CMD_WRITEBYTE				"WRITEBYTE"					/**< Writes 1 bytes to Specified Address*/


void CommandList_Initialize();
bool CompareTwoString(char *buf1, char *buf2, int size);
int GetCmdLineArg(char *buf);
void ProcessCommand(char *buf);
void RemoveCRLF(char *buf);
void Command_Monitor();
