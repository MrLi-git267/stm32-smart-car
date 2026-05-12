#ifndef BEEP_H
#define BEEP_H

#include "stm32f10x.h"

#define BEEP_ON GPIO_WriteBit(GPIOA, GPIO_Pin_15,Bit_SET);
#define BEEP_OFF GPIO_WriteBit(GPIOA, GPIO_Pin_15,Bit_RESET);
#define BEEP_TURN GPIOA->ODR^=1<<15

void BEEP_Config(void);

#endif
