#include "delay.h"



//时间片
//系统定时器中断服务函数
//1ms进入一次
uint32_t ledtime1 = 0;
uint32_t ledtime2 = 0;
uint32_t ledtime3 = 0;
uint16_t Sr04_Time=0;
uint16_t Steer_Time=0;
void SysTick_Handler(void)
{
	ledtime1++;
	ledtime2++;
	ledtime3++;
	Sr04_Time++;
	Steer_Time++;
}

void Delay_us(uint32_t time)
{
	while(time--)
		delay_1us();
}

void Delay_ms(uint32_t time)
{
	uint64_t ms = time*1000;
	while(ms--)
	{
		delay_1us();
	}
}




