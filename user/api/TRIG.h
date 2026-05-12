#ifndef _TRIG_H
#define _TRIG_H

#include "stm32f10x.h"
#define TRIG(x)	GPIO_WriteBit(GPIOB,GPIO_Pin_14,(BitAction)x)
#define ECHO		GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_6)
extern volatile float Len;

//float Get_Lenth(void);
void TRIG_Config(void);
void Trig_Set(void);
void Dodge(void);

#endif
