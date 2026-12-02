/*
    Comm Driver

*/

#include "Data_Types.h"
#include "Structures.h"
#include "IRQHandler.h"
#include "CommDriver.h"
#include <stdio.h>

extern struct structDriver Drivers[DEVICE_DRIVER_TYPES_SIZE];

void Initialize_CommDriver()
{
}

void SendToHyperTerminal(char* Buffer)
{

}

bool Wait_For_Device_ACK(struct structBuffer *ptrBuffer, enum DEVICE_DRIVER_TYPES Drive_ID)
{
	bool results = false;

	switch(ptrBuffer->Wait_States)
	{
		case WAIT_COMMON_STATES_START:
			ptrBuffer->Wait_timeout = WACKWAITTIMEOUT;
			ptrBuffer->Wait_States = WAIT_COMMON_STATES_TEST;
			break;
		case WAIT_COMMON_STATES_TEST:
			if(Read_IRQ_Value() == Drive_ID)
			{
				results = true;
			}
			else
			{
				ptrBuffer->Wait_timeout--;
				if(ptrBuffer->Wait_timeout > 0)
				{
					ptrBuffer->Wait_States = WAIT_COMMON_STATES_START;
				}
				else
				{
					ptrBuffer->Status = COMMSTATUS_TIMEDOUT;
					results = true;
				}
			}
			break;	
	}
	return results;
}

void Generic_Read_StateMachineByPtr(struct structDriver *Drivers)
{
	switch (Drivers->Read_Buffer.Read_States)
	{
	case READ_MONITOR_STATES_START:
		// Since I do not have the same hardare. I'm going to comment out this code for now
//		if ((PORTD.IN & CPU_nInt) == 0)
//		{
			Drivers->Read_Buffer.Read_States = READ_MONITOR_STATES_WAITFORACK;
//		}
		break;
	case READ_MONITOR_STATES_WAITFORACK:
		if (Wait_For_Device_ACK(&Drivers->Read_Buffer, Drivers->Drive_ID))
		{
			// This means that the data in stable and on the bus
			char lastValue = *Drivers->ptrPort;
			Drivers->Read_Buffer.LastValue = lastValue;
			if (lastValue != EOL)
			{
				Drivers->Read_Buffer.Buffer[Drivers->Read_Buffer.index] = lastValue;
				if (Drivers->Read_Buffer.index < Drivers->Read_Buffer.bufferSize)
				{
					Drivers->Read_Buffer.index++;
				}
			}
			Drivers->Read_Buffer.Read_States = READ_MONITOR_STATES_COMPLETED;
		}
		break;
	case READ_MONITOR_STATES_COMPLETED:
		Drivers->Read_Buffer.Read_States = READ_MONITOR_STATES_START;
		// reset state machine
		Drivers->Read_Buffer.Status = COMMSTATUS_COMPLETE;
		Drivers->ComStates = COMDRIVESTATESIDLE;

		// Send to Hype terminal, once we get the last character.
		if (Drivers->Read_Buffer.LastValue == EOL)
		{
			SendToHyperTerminal(&Drivers->Read_Buffer.Buffer[0]);
			// Reset buffers
			Drivers->Read_Buffer.index = 0;
			Drivers->Read_Buffer.bufferSize = BUFFER_SIZE;
			memset((char *)&Drivers->Read_Buffer.Buffer, 0,  BUFFER_SIZE + 1);
		}
		break;
	}
}

void Generic_Write_StateMachineByPtr(struct structDriver *Drivers)
{
		switch(Drivers->Write_Buffer.Write_States)
	{
		case WRITE_MONITOR_STATES_START:
			// Next we need to put the data on the bus
			*Drivers->ptrPort = Drivers->Write_Buffer.Buffer[Drivers->Write_Buffer.index];
			Drivers->Write_Buffer.Write_States = WRITE_MONITOR_STATES_WAITFORACK;
			Drivers->Write_Buffer.Wait_States = WAIT_COMMON_STATES_START;
			break;
		case WRITE_MONITOR_STATES_WAITFORACK:
			// Return of a true means that we received ACK.(or the devices Int Line goes low)
			if(Wait_For_Device_ACK(&Drivers->Write_Buffer, Drivers->Drive_ID))
			{
				// Raise CS in response to getting the Int(low) this
				// tells the device to more to its next state.
				Drivers->Write_Buffer.Write_States = WRITE_MONITOR_STATES_WAITFORCOMPLETE;
				Drivers->Write_Buffer.Wait_States = WAIT_COMMON_STATES_START;
			}
			break;
		case WRITE_MONITOR_STATES_WAITFORCOMPLETE:
			// Return of a true means that we received ACK.
			// ACK (Device int line (high) indicating that the sequence is complete.
			if (Wait_For_Device_ACK(&Drivers->Write_Buffer, Drivers->Drive_ID))
			{
				// Point to the next value
				if(Drivers->Write_Buffer.index < Drivers->Write_Buffer.bufferSize)
				{
					Drivers->Write_Buffer.index++;
				}

				// If we are all done then flush the buffer.-
				if(Drivers->Write_Buffer.Buffer[Drivers->Write_Buffer.index] == 0)
				{
					Drivers->Write_Buffer.index = 0;
					Drivers->Write_Buffer.bufferSize = BUFFER_SIZE;
					memset((char *)&Drivers->Write_Buffer.Buffer, 0,  BUFFER_SIZE + 1);
				}
				Drivers->Write_Buffer.Write_States = WRITE_MONITOR_STATES_START;
				Drivers->ComStates = COMDRIVESTATESIDLE;
			}
			break;
	}

}

void Generic_StateMachineByPtr(struct structDriver *Drivers)
{

	switch (Drivers->ComStates)
	{
	case COMDRIVESTATESIDLE:
			if(Drivers->Drive_ID == (enum DEVICE_DRIVER_TYPES) Read_IRQ_Value())
			{
				Drivers->ComStates = COMDRIVESTATES_READ;
			}
			else if(Drivers->Write_Buffer.Buffer[Drivers->Write_Buffer.index] != 0)		// 0 Indicates No more data to send.
			{
				Drivers->ComStates = COMDRIVESTATES_WRITE;
			}
		break;
	case COMDRIVESTATES_READ:
		Generic_Read_StateMachineByPtr(Drivers);
		break;
	case COMDRIVESTATES_WRITE:
		Generic_Write_StateMachineByPtr(Drivers);
		break;
	}
}

