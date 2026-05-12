#ifndef MOTOR_H
#define MOTOR_H

#include "stm32f10x.h"

void MOTOR_config(void);

extern uint16_t CCR1_Val;
extern uint16_t CCR2_Val;
extern uint16_t CCR3_Val;
extern uint16_t CCR4_Val;

void LF_Con(int Speed);
void RB_Con(int Speed);
void LB_Con(int Speed);
void RF_Con(int Speed);
void Car_stop(void);

#endif
