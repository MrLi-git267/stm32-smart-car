#include "tk.h"
#include "motor.h"

void TK_config(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure = {0};
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
}


void TK_Find(void)
{
	switch(TK_GET)
	{
		// 0 0 0 0 0
		case 0x00:LF_Con(0);RF_Con(0);
							LB_Con(0);RB_Con(0);break;
		// 0 0 1 0 0
		case 0x04:LF_Con(800);RF_Con(800);
							LB_Con(800);RB_Con(800);break;
		// 0 1 0 0 0
		case 0x08:LF_Con(0);RF_Con(700);
							LB_Con(0);RB_Con(700);break;
		// 1 0 0 0 0
		case 0x10:LF_Con(-400);RF_Con(999);
							LB_Con(-400);RB_Con(999);break;
		// 1 1 0 0 0
		case 0x18:LF_Con(0);RF_Con(999);
							LB_Con(0);RB_Con(999);break;
		// 0 1 1 0 0
		case 0x0C:LF_Con(0);RF_Con(700);
							LB_Con(0);RB_Con(700);break;
		// 1 1 1 0 0
		case 0x1C:LF_Con(-600);RF_Con(700);
							LB_Con(-600);RB_Con(700);break;
		// 0 0 0 1 0
		case 0x02:LF_Con(700);RF_Con(0);
							LB_Con(700);RB_Con(0);break;
		// 0 0 0 0 1
		case 0x01:LF_Con(800);RF_Con(-400);
							LB_Con(800);RB_Con(-400);break;
		// 0 0 0 1 1
		case 0x03:LF_Con(999);RF_Con(0);
							LB_Con(999);RB_Con(0);break;
		// 0 0 1 1 0
		case 0x06:LF_Con(700);RF_Con(0);
							LB_Con(700);RB_Con(0);break;
		// 0 0 1 1 1
		case 0x07:LF_Con(999);RF_Con(-800);
							LB_Con(999);RB_Con(-800);break;
	}
}

