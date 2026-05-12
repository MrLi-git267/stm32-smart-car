#include "steer.h"
#include "delay.h"

void STEER_config(void)
{
	/************** 配置GPIO **************/
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
		GPIO_InitTypeDef GPIO_InitStructure={0};
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_11;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStructure);
		/************** 配置时基单元 **************/
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
		TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure={0};
		// 重装载值
		TIM_TimeBaseStructure.TIM_Period = 20000-1;
		// 预分频值
		TIM_TimeBaseStructure.TIM_Prescaler = 72-1;
		// 计数模式
		TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
		TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);
		/************** 配置输出比较 **************/
		TIM_OCInitTypeDef  TIM_OCInitStructure={0};
		// PWM1模式
		TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
		// 输出状态
		TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
		// 比较值
		TIM_OCInitStructure.TIM_Pulse = 1500;
		// 极性
		TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
		
		// TIM1通道1初始化
		TIM_OC1Init(TIM1, &TIM_OCInitStructure);
		TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);
		
		// TIM1通道4初始化
		TIM_OC4Init(TIM1, &TIM_OCInitStructure);
		TIM_OC4PreloadConfig(TIM1, TIM_OCPreload_Enable);
		
		TIM_CtrlPWMOutputs(TIM1, ENABLE);
		TIM_Cmd(TIM1, ENABLE);	
}

void steer_con(uint8_t STEER,uint8_t ANGLE)
{
	uint16_t OC_Value=0;
	OC_Value = 11*ANGLE+500;
	if(STEER==1)
	{
		TIM_SetCompare1(TIM1,OC_Value);
	}
	else if(STEER==2)
	{
		TIM_SetCompare4(TIM1,OC_Value);
	}
}

/*for(int i=0;i<180;i++)
{
steer_con(1,i);
steer_con(2,i);
Delay_ms(15);
}
for(int j=180;j>0;j--)
{
steer_con(1,j);
steer_con(2,j);
Delay_ms(15);
}*/



