#ifndef IRQHANDLER_H
#define IRQHANDLER_H

#include "Data_Types.h"

#define IRQ_NONE 99		// there are only a possible 12 states, so 99 just a random number to use 
enum IRQ_PROCESSING
{
	IRQ_PROCESSING_DISABLED,
	IRQ_PROCESSING_ENABLED
};

void Initialize_IRQ();
void IRQ_Processing(enum IRQ_PROCESSING state);
void IRQHandler(void);
uchar Read_IRQ_Value();

#endif
