#include "led.h"
#include "delay.h"



void LED_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure = {0};
	//1.打开时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

/* Configure PD0 and PD2 in output pushpull mode */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
}


void led_ls(void)
{
	static uint8_t state = 0;
    switch(state)
    {
        case 0:LED1_ON;LED2_OFF;LED3_OFF;break;
        case 1:LED1_OFF;LED2_ON;LED3_OFF;break;
        case 2:LED1_OFF;LED2_OFF;LED3_ON;break;
		  case 3:LED1_OFF;LED2_ON;LED3_OFF;break;
    }
		Delay_ms(500);
    state++;
    state%=4;
}
