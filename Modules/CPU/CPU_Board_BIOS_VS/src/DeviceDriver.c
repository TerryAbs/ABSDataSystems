/*
    Device Driver

    The Ports where the different modules are plug in to are not specific.
    You can plug any device into any port.

    The purpose of this code is to walk through the ports to see if there are any
    modules attached.

    The CPU will issue a GetDeviceID to the port and if there is a response; this
    response will then be entered in the Driver table.

    The DriverList is used to translate the GetDrviceID string in to an enumerated value.
    It is this value that will be placed in the Driver Table.

    For Two devices to send data betweeen deviced, the CPU will use the Enumberated Value
    (Driver_ID) to look up the correct driver.

    1. Initialize the DriverList.
        This consists of reading the Device Name and storing the Size back into the table.
        Later on, when we collect the DeviceID, the compare routine will use the size to
        verify that we have the correct value in the list.

    2. We need to initialize the buffers to Zero
*/

#include "DeviceDriver.h"
#include "Data_Types.h"
#include "Structures.h"
#include "CommDriver.h"
#include <string.h>


// For now, lets set up the driver for the state machine to be the generic call back 
// This allows for custom drivers to be used in the future.
const char DEVICE_NAME_ADC[]				= "ADC";
const char DEVICE_NAME_DAC[]				= "DAC";
const char DEVICE_NAME_DIGITAL_INPUT[]		= "DIGITAL_INPUT";
const char DEVICE_NAME_DIGITAL_OUTPUT[]		= "DIGITAL_OUTPUT";
const char DEVICE_NAME_DISPLAY_TEXT[]		= "DISPLAY_T";
const char DEVICE_NAME_DISPLAY_GRAPHIC[]	= "DISPLAY_G";
const char DEVICE_NAME_FTDI[]				= "FDTI";
const char DEVICE_NAME_KEYBOARD_MOUSE[]		= "Keyboard/Mouse";
const char DEVICE_NAME_RELAY[]				= "RELAY";
const char DEVICE_NAME_SD_CARD[]			= "SD Card";
const char DEVICE_NAME_SOUND[]				= "SoundCard";
const char DEVICE_NAME_WIFI[]				= "WIFI";

const struct structDriverList DriverList[] = {
    { DEVICE_NAME_ADC,              sizeof(DEVICE_NAME_ADC), 				DEVICE_DRIVER_TYPES_ADC, Generic_StateMachineByPtr },
    { DEVICE_NAME_DAC,              sizeof(DEVICE_NAME_DAC), 				DEVICE_DRIVER_TYPES_DAC, Generic_StateMachineByPtr },
    { DEVICE_NAME_DIGITAL_INPUT,    sizeof(DEVICE_NAME_DIGITAL_INPUT), 		DEVICE_DRIVER_TYPES_DIGITAL_INPUT, Generic_StateMachineByPtr },
    { DEVICE_NAME_DIGITAL_OUTPUT,   sizeof(DEVICE_NAME_DIGITAL_OUTPUT), 	DEVICE_DRIVER_TYPES_DIGITAL_OUTPUT, Generic_StateMachineByPtr },
    { DEVICE_NAME_DISPLAY_TEXT,     sizeof(DEVICE_NAME_DISPLAY_TEXT), 		DEVICE_DRIVER_TYPES_DISPLAY_TEXT, Generic_StateMachineByPtr },
    { DEVICE_NAME_DISPLAY_GRAPHIC,  sizeof(DEVICE_NAME_DISPLAY_GRAPHIC), 	DEVICE_DRIVER_TYPES_DISPLAY_GRAPHIC, Generic_StateMachineByPtr },
    { DEVICE_NAME_FTDI,             sizeof(DEVICE_NAME_FTDI), 				DEVICE_DRIVER_TYPES_FTDI, Generic_StateMachineByPtr },
    { DEVICE_NAME_KEYBOARD_MOUSE,   sizeof(DEVICE_NAME_KEYBOARD_MOUSE), 	DEVICE_DRIVER_TYPES_KEYBOARD_MOUSE, Generic_StateMachineByPtr },
    { DEVICE_NAME_RELAY,            sizeof(DEVICE_NAME_RELAY), 				DEVICE_DRIVER_TYPES_RELAY, Generic_StateMachineByPtr },
    { DEVICE_NAME_SD_CARD,          sizeof(DEVICE_NAME_SD_CARD), 			DEVICE_DRIVER_TYPES_SD_CARD, Generic_StateMachineByPtr },
    { DEVICE_NAME_SOUND,            sizeof(DEVICE_NAME_SOUND), 				DEVICE_DRIVER_TYPES_SOUND, Generic_StateMachineByPtr },
    { DEVICE_NAME_WIFI,             sizeof(DEVICE_NAME_WIFI), 				DEVICE_DRIVER_TYPES_WIFI, Generic_StateMachineByPtr },
};

#define DriverList_Size  sizeof(DriverList)/sizeof(struct structDriverList)

static struct structDriver Drivers[DEVICE_DRIVER_TYPES_SIZE];
static volatile DriverIndex;

void Initialize_Driver()
{
    int i;
    // This code calculates the size of the string, Which is needed later when converting String Name to ID
    for (i = 0; i < DEVICE_DRIVER_TYPES_SIZE; i++) {
        Drivers[i].Drive_ID = (enum DEVICE_DRIVER_TYPES) i;
        Drivers[i].ptrPort = (uchar *)(FIRSTPORTADDRESS + i);

		Drivers[i].Read_Buffer.index = 0;
		Drivers[i].Read_Buffer.bufferSize = BUFFER_SIZE;
		memset((char *)&Drivers[i].Read_Buffer.Buffer, 0,  BUFFER_SIZE + 1);

		Drivers[i].Write_Buffer.index = 0;
		Drivers[i].Write_Buffer.bufferSize = BUFFER_SIZE;
		memset((char *)&Drivers[i].Write_Buffer.Buffer, 0,  BUFFER_SIZE + 1);

        Drivers[i].ComStates = COMDRIVESTATESIDLE;
        Drivers[i].StateMachineWithPointer = Generic_StateMachineByPtr;
    }
    DriverIndex = 0;
}

static int dataDriver;
void Initialize_DeviceDriver()
{
	dataDriver =0;
    Initialize_Driver();
}


void Process_Drivers()
{
    // This code walks through the list of drivers,
    // on at a time, to simulate threads.
    // This allows the main function to have code that can be
    // executed between calls to the Devices.
    Drivers[DriverIndex].StateMachineWithPointer(&Drivers[DriverIndex]);
	*Drivers[DriverIndex].ptrPort = dataDriver;

    DriverIndex++;
    if (DriverIndex == DEVICE_DRIVER_TYPES_SIZE)
    {
        DriverIndex =0;
		dataDriver++;
    }
}

