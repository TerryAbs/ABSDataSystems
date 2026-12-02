/*
 * CommPort.c
 *
 * Created: 08/16/2023 3:32:05 AM
 *  Author: Terry
 */ 
 #include <stdio.h>
 #include <string.h>
#include "string.h"
#include "CommPort.h"
static int CommPort_Index = 0;
static char CommPort_Rec_Buffer[COMMPORTBUFSIZE + 1];
static char CommPort_Send_Buffer[COMMPORTBUFSIZE + 1];
static enum COMMPORT_STATES CommPort_State = WAITING;

void Initialize_CommPort()
{
    USART_1_initialization();
    Reset_Rec_CommBuffer();
	Reset_Send_CommBuffer();
}

void Reset_Rec_CommBuffer()
{
    // I always create and initialize the working buffer to size +1.
    // This helps to protect against someone trying to R/W past buffer size crashing the application
    memset((char *) CommPort_Rec_Buffer, 0, COMMPORTBUFSIZE  + 1);
    CommPort_State = WAITING;
    CommPort_Index = 0;
}

void Reset_Send_CommBuffer()
{
	// I always create and initialize the working buffer to size +1.
	// This helps to protect against someone trying to R/W past buffer size crashing the application
	memset((char *) CommPort_Send_Buffer, 0, COMMPORTBUFSIZE  + 1);
}

char *Get_Send_BufferPtr()
{
	return &CommPort_Send_Buffer[0];
}

void CommPort_Monitor()
{
    if (CommPort_State == WAITING)
    {
        // Check status to see if there is any data.
        if (USART_1_is_rx_ready() == true)
        {
            char c = USART_1_read();
            if (c == EOT )
            {
				// Test for now command from the terminal
				if((CommPort_Rec_Buffer[0] == 0x0d) && (CommPort_Index == 1))
				{
					SendTerminalPrompt();
					Reset_Rec_CommBuffer();
				}
				else
				{
					// We don't store the EOT Character.
					CommPort_State = READY;
				}
            }
            else
            {
                CommPort_Rec_Buffer[CommPort_Index] = c;
                // increment the buffer pointer to the next location
                CommPort_Index++;
                if (CommPort_Index > COMMPORTBUFSIZE)
                {
                    // This places us in a bad position, 
                    // The buffer pointer is past end and there is still no valid terminator from the desktop
                    // I assume that a character has been dropped. 
                    // Flush buffer, reset and start over.
                    Reset_Rec_CommBuffer();
                }
            }
        }
    }    
}

char *CommPort_ReadBuffer()
{
    char *results = NULL;
    if (CommPort_State == READY)
    {
        results = (char *) CommPort_Rec_Buffer;
    }
    return results;
}

int CommPort_GetSize()
{
    return CommPort_Index;
}

void CommPort_SendCharacter(char c)
{
    while (true)
    {
        if (USART_1_is_tx_ready()) // TRYING THIS FOR NOW. BUT I NEVER SEE VALUE ON OTHER SIDE
        {
            USART_1_write(c);
            break;
        }
    }
}

void CommPort_Write_Buffer(char *buf)
{
    // Loop forever; Not really
    while (true)
    {
        // get a character from the buffer
        char c = *buf;
        // Test to see if it's NULL
        if (c == 0)
        {
            // If so, automatically send the EOT.
            // This way any calling code does not need to add it.
            // The driver will handle it.

			// Not used in this version
			// This version. just allow the data to flow as is.
			#if 0
				CommPort_SendCharacter(EOT);
			#endif
            break;
        }
        else
        {
            // Getting here means we have something to send.
            CommPort_SendCharacter(c);
            // Update the pointer
            buf++;
        }
    }
    // Once the response has been sent
    // Automatically reset the in coming buffer and state machine
    Reset_Rec_CommBuffer();
}

void SendTerminalPrompt()
{
	#ifdef ShowHyperTerminalPrompt
		CommPort_Write_Buffer("\n>");
	#endif
}