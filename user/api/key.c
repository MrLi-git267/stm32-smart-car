#include "key.h"
#include "delay.h"
typedef unsigned char u8;


void KEY_Confing(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
/* Configure PD0 and PD2 in output pushpull mode */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;

	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
}

u8 KEY_Scan1(void)
{   
	 uint16_t t = 0;
    if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0) 
    {
        Delay_ms(10);
        if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0)
        {
            while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0)
            {
					t++;
					Delay_ms(10);
				}
				if(t >= 15)
				{
					return 2; // long
				}
				else
				{
					return 1; // shhort
				}
        }
    }
    return 0;
}
