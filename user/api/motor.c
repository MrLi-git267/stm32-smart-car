#include "motor.h"
#include "delay.h"
#include "string.h"
#include "ble.h"

uint16_t CCR1_Val = 999;
uint16_t CCR2_Val = 999;
uint16_t CCR3_Val = 999;
uint16_t CCR4_Val = 999;

void MOTOR_config(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB , ENABLE);
			
		GPIO_InitTypeDef GPIO_InitStructure = {0};
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

		GPIO_Init(GPIOA, &GPIO_InitStructure);

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1| GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8| GPIO_Pin_9;
		GPIO_Init(GPIOB, &GPIO_InitStructure);
		
		/************** 配置时基单元 **************/
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
		TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
		// 重装载值	
		TIM_TimeBaseStructure.TIM_Period = 1000-1;
		// 预分频值
		TIM_TimeBaseStructure.TIM_Prescaler = 72-1;
		// 计数模式
		TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
		TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
		TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);
		
		
		TIM_OCInitTypeDef  TIM_OCInitStructure;
		/* PWM1 Mode configuration: Channel1 */
		TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
		TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
		TIM_OCInitStructure.TIM_Pulse = 0; //比较值
		TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	
			// TIM3通道1初始化
		TIM_OC1Init(TIM3, &TIM_OCInitStructure);
		TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
			// TIM3通道2初始化
		TIM_OC2Init(TIM3, &TIM_OCInitStructure);
		TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
			// TIM3通道3初始化
		TIM_OC3Init(TIM3, &TIM_OCInitStructure);
		TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
			// TIM3通道4初始化
		TIM_OC4Init(TIM3, &TIM_OCInitStructure);
		TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);
			
			// TIM4通道1初始化
		TIM_OC1Init(TIM4, &TIM_OCInitStructure);
		TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable);
			// TIM4通道2初始化
		TIM_OC2Init(TIM4, &TIM_OCInitStructure);
		TIM_OC2PreloadConfig(TIM4, TIM_OCPreload_Enable);
			// TIM4通道3初始化
		TIM_OC3Init(TIM4, &TIM_OCInitStructure);
		TIM_OC3PreloadConfig(TIM4, TIM_OCPreload_Enable);
			// TIM4通道4初始化
		TIM_OC4Init(TIM4, &TIM_OCInitStructure);
		TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);
			
			// 重装载值预装载使能
		 TIM_ARRPreloadConfig(TIM3, ENABLE);
		 TIM_ARRPreloadConfig(TIM4, ENABLE);

		 TIM_Cmd(TIM3, ENABLE);
		 TIM_Cmd(TIM4, ENABLE);
}

void LF_Con(int Speed)
{
	if(Speed>=0)
	{
		TIM_SetCompare1(TIM3,Speed);
		TIM_SetCompare2(TIM3,0);
	}
	else
	{
		TIM_SetCompare1(TIM3,0);
		TIM_SetCompare2(TIM3,-Speed);
	}
}

void RB_Con(int Speed)
{
	if(Speed>=0)
	{
		TIM_SetCompare4(TIM3,-Speed);
		TIM_SetCompare3(TIM3,0);
	}
	else
	{
		
		TIM_SetCompare4(TIM3,0);
		TIM_SetCompare3(TIM3,Speed);
	}
}


void LB_Con(int Speed)
{
	if(Speed>=0)
	{
		TIM_SetCompare1(TIM4,Speed);
		TIM_SetCompare2(TIM4,0);
	}
	else
	{
		TIM_SetCompare1(TIM4,0);
		TIM_SetCompare2(TIM4,-Speed);
	}
}


void RF_Con(int Speed)
{
	if(Speed>=0)
	{
		TIM_SetCompare3(TIM4,0);
		TIM_SetCompare4(TIM4,Speed);
	}
	else
	{
		TIM_SetCompare3(TIM4,-Speed);
		TIM_SetCompare4(TIM4,0);
	}
}

void Car_stop(void)
{
	LF_Con(0);RF_Con(0);
   LB_Con(0);RB_Con(0);
}



