#include "wifi.h"
#include "motor.h"
#include "string.h"
#include "steer.h"
#include "delay.h"

void Wifi_config(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB , ENABLE);
		GPIO_InitTypeDef GPIO_InitStructure = {0};
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
		GPIO_Init(GPIOB , &GPIO_InitStructure);
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_Init(GPIOB, &GPIO_InitStructure); 
		
		
		// 配置NVIC
		NVIC_InitTypeDef NVIC_InitStructure={0};
		NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
		
		RCC_APB1PeriphClockCmd( RCC_APB1Periph_USART3,ENABLE);
		USART_InitTypeDef USART_InitStructure = {0};
		USART_InitStructure.USART_BaudRate = 9600;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		USART_InitStructure.USART_Parity = USART_Parity_No;
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
		USART_Init(USART3, &USART_InitStructure);
		
		
		USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
		USART_ITConfig(USART3, USART_IT_IDLE, ENABLE);
		

		USART_Cmd(USART3, ENABLE);
}

uint8_t WiFi_Data[10]={0};
uint8_t WiFi_Cnt=0;
uint8_t WiFi_Flag=0;

void USART3_IRQHandler(void)
{
	uint8_t Data=0;
	// 接收中断触发
	if(USART_GetITStatus(USART3,USART_IT_RXNE)==1)
	{
		// 接收来自wifi的数据
		Data = USART_ReceiveData(USART3);
		WiFi_Data[WiFi_Cnt] = Data;
		WiFi_Cnt++;

		// 将接收到的wifi数据转发给串口1，就可以再串口助手中看到
		USART1->DR = Data;
		USART_ClearITPendingBit(USART3,USART_IT_RXNE);
	}
	if(USART_GetITStatus(USART3,USART_IT_IDLE)==1)
	{
		WiFi_Flag = 1;
		USART3->SR;
		USART3->DR;
	}
}

//0:停止 1:向左 2:向右 3:向上 4:向下
uint8_t  STEER_DIR=0;

void WiFi_Analysis(void)
{
	if(WiFi_Flag==1)
	{
		if(WiFi_Data[0]==0xAA && WiFi_Data[1]==0x55)
		{
			// 控制小车移动
			switch(WiFi_Data[2])
			{
				case 0x00:LF_Con(0);RF_Con(0);
									LB_Con(0);RB_Con(0);break;
				case 0x01:LF_Con(999);RF_Con(999);
									LB_Con(999);RB_Con(999);break;
				case 0x02:LF_Con(-999);RF_Con(-999);
									LB_Con(-999);RB_Con(-999);break;
				case 0x03:LF_Con(-999);RF_Con(999);
									LB_Con(-999);RB_Con(999);break;
				case 0x04:LF_Con(999);RF_Con(-999);
									LB_Con(999);RB_Con(-999);break;
			}
			
			// 舵机控制
			switch(WiFi_Data[3])
			{
				case 0x05://停止
							STEER_DIR=0;
							break;
				case 0x06://向左
							STEER_DIR=1;
							break;
				case 0x07://向右
							STEER_DIR=2;
							break;
				case 0x08://向上
							STEER_DIR=3;
							break;
				case 0x09://向下
							STEER_DIR=4;
							break;
			}
			WiFi_Cnt = 0;
			memset(WiFi_Data,0,sizeof(WiFi_Data));
			WiFi_Flag = 0;
		}		
	}
}



