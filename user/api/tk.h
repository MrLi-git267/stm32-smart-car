#ifndef __TK_H
#define __TK_H

#include "stm32f10x.h"
#include <stdio.h>

#define OUT1 GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_7)
#define OUT2 GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_8)
#define OUT3 GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_9)
#define OUT4 GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_10)
#define OUT5 GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_11)

//#define TK_GET	((OUT1<<4)|(OUT2<<3)|(OUT3<<2)|(OUT4<<1)|OUT5)
#define TK_GET	((OUT5<<4)|(OUT4<<3)|(OUT3<<2)|(OUT2<<1)|OUT1)


void TK_config(void);
void TK_Find(void);

#endif 
