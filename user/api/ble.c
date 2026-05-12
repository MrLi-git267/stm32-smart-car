#include "ble.h"
#include "led.h"
#include "delay.h"
#include "string.h"
#include "motor.h"

void USART2_NVIC_config(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA , ENABLE);
		GPIO_InitTypeDef GPIO_InitStructure = {0};
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
		GPIO_Init(GPIOA , &GPIO_InitStructure);
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_Init(GPIOA, &GPIO_InitStructure); 
		
		RCC_APB1PeriphClockCmd( RCC_APB1Periph_USART2,ENABLE);
		USART_InitTypeDef USART_InitStructure;
		USART_InitStructure.USART_BaudRate = 9600;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		USART_InitStructure.USART_Parity = USART_Parity_No;
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
		USART_Init(USART2, &USART_InitStructure);
		
		
		USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
		USART_ITConfig(USART2, USART_IT_IDLE, ENABLE);
		
		
		NVIC_InitTypeDef NVIC_InitStructure;
		NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);

		USART_Cmd(USART2, ENABLE);
}

uint8_t Ble_Data[10] = {0};
uint8_t Ble_count = 0;
uint8_t Ble_flag = 0;


void USART2_IRQHandler(void)
{
	uint8_t Data = 0 ;
	// 判断是否是USART2的接收非空中断(接收到数据中断)触发
	if (USART_GetITStatus(USART2, USART_IT_RXNE) == 1)
	{
		// 读取USART2接收数据寄存器中的数据，并保存到Data变量
		Data = USART_ReceiveData(USART2);
		Ble_Data[Ble_count] = Data;
		Ble_count++;
		//将接收到的数据通过USART1回发出去
		USART1->DR = Data;
		//清除USART2的接收非空中断挂起位
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);
	}
	//额外检查是否是IDLE中断(串口空闲中断)触发
	if (USART_GetITStatus(USART2, USART_IT_IDLE) == 1)
	{
		Ble_flag = 1;
		//读取SR寄存器(状态寄存器)，清除IDLE中断标志
		USART2->SR;
		USART2->DR;
	}
	
	
}

void Ble_Analysis(void)
{
    if(Ble_flag==1)
    {
			GPIOC->ODR^=1<<0;
        if(Ble_Data[0]==0xAA && Ble_Data[1]==0x55)
        {
            switch(Ble_Data[2])
            {
                case 0x00:LF_Con(0);RF_Con(0);
                          LB_Con(0);RB_Con(0);break;
					
                case 0x01:LF_Con(799);RF_Con(799);
                          LB_Con(799);RB_Con(799);break;
					
                case 0x02:LF_Con(-999);RF_Con(-999);
                          LB_Con(-999);RB_Con(-999);break;
					
                case 0x03:LF_Con(-999);RF_Con(999);
                          LB_Con(-999);RB_Con(999);break;
					
                case 0x04:LF_Con(999);RF_Con(-999);
                          LB_Con(999);RB_Con(-999);break;
            }
        }
		  Ble_count = 0;
        memset(Ble_Data,0,sizeof(Ble_Data));
        Ble_flag = 0;
    }
}

