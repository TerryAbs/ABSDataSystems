#ifndef MAIN_H
#define MAIN_H


#include "Data_Types.h"

enum PORTLIST 
{
    PORTLIST_PC_PORT_0 = 0,
    PORTLIST_PC_PORT_1 = 1,
    PORTLIST_PC_PORT_2 = 2,
    PORTLIST_PC_PORT_3 = 3,
    PORTLIST_PC_PORT_4 = 4,
    PORTLIST_PC_PORT_5 = 5,
    PORTLIST_PC_PORT_6 = 6,
    PORTLIST_PC_PORT_7 = 7,
    PORTLIST_PC_PORT_8 = 8,
    PORTLIST_PC_PORT_9 = 9,
    PORTLIST_PC_PORT_10 = 10,
    PORTLIST_PC_PORT_11 = 11,
    PORTLIST_PC_PORT_12 = 12,
    PORTLIST_PC_Z80 = 13,
    PORTLIST_INT_CONTROLLER = 14,
    PORTLIST_PAGE_REGISTER = 15
};

//Peripherial_Select_Controller
//void WritePort(enum PORTLIST port, char data);
void WritePort(char port, char data);
void ReadPort(enum PORTLIST port);

#define	PC_Port_0	*( volatile uchar * )0x7FF0
#define	PC_Port_1	*( volatile uchar * )0x7FF1
#define	PC_Port_2	*( volatile uchar * )0x7FF2
#define	PC_Port_3	*( volatile uchar * )0x7FF3
#define	PC_Port_4   *( volatile uchar * )0x7FF4
#define	PC_Port_5   *( volatile uchar * )0x7FF5
#define	PC_Port_6	*( volatile uchar * )0x7FF6
#define	PC_Port_7	*( volatile uchar * )0x7FF7
#define	PC_Port_8	*( volatile uchar * )0x7FF8
#define	PC_Port_9	*( volatile uchar * )0x7FF9
#define	PC_Port_10	*( volatile uchar * )0x7FFA
#define	PC_Port_11	*( volatile uchar * )0x7FFB
#define	PC_Port_12	*( volatile uchar * )0x7FFC
#define	PC_Z80	   *( volatile uchar * )0x7FFD
#define	Int_Controller	*( volatile uchar * )0x7FFE
#define	Page_Register	*( volatile uchar * )0x7FFF

#endif
