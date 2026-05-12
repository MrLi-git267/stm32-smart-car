#include "usart.h"
#include "led.h"
#include "delay.h"

uint8_t Rec_Data = 0;

void USART1_IRQHandler(void)
{
		// 判断是否是USART1的接收非空中断(RXNE)触发
	if (USART_GetITStatus(USART1, USART_IT_RXNE) == 1)
	{
		//读取USART1接收数据寄存器(DR)中的字节数据，保存到Rec_Data变量
		 Rec_Data = USART_ReceiveData(USART1);
		//将接收到的数据直接写入USART2的数据寄存器(DR)，透传到USART2
		 USART2->DR = Rec_Data;

		//清除USART1的RXNE中断挂起位
		 USART_ClearITPendingBit(USART1, USART_IT_RXNE);
		//额外检查是否触发了USART1的IDLE空闲中断
		 if (USART_GetITStatus(USART1, USART_IT_IDLE) == 1)
		{
			//读取USART1状态寄存器(SR)，清除IDLE中断标志
			USART1->SR;
			USART1->DR;
		}
	}
}

void USART_NVIC_config(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_USART1, ENABLE);
		NVIC_InitTypeDef NVIC_InitStructure;

		/* Configure the NVIC Preemption Priority Bits */  
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

		/* Enable the USARTy Interrupt */
		NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);


		GPIO_InitTypeDef GPIO_InitStructure = {0};
	
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
		GPIO_Init(GPIOA , &GPIO_InitStructure);

		/* Configure USARTz Tx as alternate function open-drain */
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_Init(GPIOA, &GPIO_InitStructure); 

		USART_InitTypeDef USART_InitStructure;
		USART_InitStructure.USART_BaudRate = 9600;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		USART_InitStructure.USART_Parity = USART_Parity_No;
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
		
		USART_Init(USART1, &USART_InitStructure);
		USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
		USART_ITConfig(USART1, USART_IT_IDLE, ENABLE);

		USART_Cmd(USART1, ENABLE);

		
}



