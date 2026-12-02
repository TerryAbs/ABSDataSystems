/*
 * CommPort.h
 *
 * Created: 08/16/2023 3:31:34 AM
 *  Author: Terry
 */ 

#include "../Usart/usart_basic.h"

#define EOT 0x0A
#define COMMPORTBUFSIZE 250

enum COMMPORT_STATES
{
    WAITING,
    READY
};

void Initialize_CommPort();
void CommPort_Monitor();
void Reset_Rec_CommBuffer();
void Reset_Send_CommBuffer();
char *Get_Send_BufferPtr();
char *CommPort_ReadBuffer();
void CommPort_Write_Buffer(char *buf);
int CommPort_GetSize();
void CommPort_SendCharacter(char c);
void SendTerminalPrompt();
void SendData(char *buf);