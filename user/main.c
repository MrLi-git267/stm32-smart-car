#include "stm32f10x.h"
#include "delay.h"
#include "stdio.h"
#include "game1.h"

#include "led.h"
#include "beep.h"
#include "key.h"
#include "usart.h"
#include "usart_NVIC.h"
#include "ble.h"
#include "lcd.h"
#include "spi.h"
#include "motor.h"
#include "TRIG.h"
#include "tk.h"
#include "steer.h"
#include "wifi.h"

//void Show_UI();

typedef enum {
    WAIT,      // 待机
    Blue,      // 蓝牙
    WIFI,      // wifi
	 TARK,      // 循迹
	 DODGE,     // 避障
	
} PageState;

extern const unsigned char gImage_three_gods[40968];
extern const unsigned char gImage_blue[12800];
extern const unsigned char gImage_wait[12800];
extern const unsigned char gImage_wifi[12800];
extern const unsigned char gImage_tark[12800];
extern const unsigned char gImage_dodge[12800];

uint16_t data = 0;


int main(void)
{
	SysTick_Config(72000); //设置系统定时器
	LED_Config();
	KEY_Confing();
	LCD_Init();
	MOTOR_config();
	USART_confid();
	USART2_NVIC_config();
	TK_config();
	STEER_config();
	
	Wifi_config();
	
	PageState current_page = WAIT;  // 初始化为待机
	uint8_t num = 0;
	LCD_Fill(0,0,128,160,WHITE);
	// 舵机控制
	int Angle1=90;
	int Angle2=90;
	while(1)
	{	
			if(Steer_Time>30) //舵机控制
			{
				switch(STEER_DIR)
				{
					case 0:break;
					case 1:
							Angle1+=5;
							if(Angle1>180)Angle1=180;
							steer_con(1,Angle1);break;
					case 2:
							Angle1-=5;
							if(Angle1<0)Angle1=0;
							steer_con(1,Angle1);break;
					case 3:
							Angle2+=5;
							if(Angle2>180)Angle2=180;
							steer_con(2,Angle2);break;
					case 4:
							Angle2-=5;
							if(Angle2<0)Angle2=0;
							steer_con(2,Angle2);break;
				}
				Steer_Time=0;
			}
		
        uint8_t key_val = KEY_Scan1(); // 仅调用一次，避免重复扫描
        if(key_val == 1) // 检测到按键按下（原始值）
        {    
				 Car_stop();
				 num++;
				 num = num%5;
				 // 切换模式
				 switch(num)
				 {
					  case 0: current_page = WAIT; break;
					  case 1: current_page = DODGE; break;
					  case 2: current_page = TARK; break;
					  case 3: current_page = Blue; break;
					  case 4: current_page = WIFI; break;
				 }
				 Delay_ms(50);
        }   
              
		switch(current_page) 
		{
			case WAIT : //待机
			{

				LCD_ShowPicture(24,40,80,80,(u8*)gImage_wait);
			}break;
			case DODGE : //避障
			{

				LCD_ShowPicture(24,40,80,80,(u8*)gImage_dodge);
				Dodge();
				Sr04_Time = 0;
				
			}break;
		   case TARK : //循迹
			{
				TK_Find();

				LCD_ShowPicture(24,40,80,80,(u8*)gImage_tark);

			}break;
			case Blue : //蓝牙
			{
				Ble_Analysis(); //蓝牙控制

				LCD_ShowPicture(24,40,80,80,(u8*)gImage_blue);

				
			}break;
			case WIFI : //wifi
			{

				LCD_ShowPicture(24,40,80,80,(u8*)gImage_wifi);
				WiFi_Analysis();
				//steer_wifi_con();
				//steer_con();
			}break;
		}
		
	}
}
/*void Show_UI()
{
	uint16_t ui_num = 0;
	switch(ui_num)
	{
		case 1 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step1); break;
		case 2 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step2); break;
		case 3 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step3); break;
		case 4 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step4); break;
		case 5 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step5); break;
		case 6 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step6); break;
		case 7 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step7); break;
		case 8 : LCD_ShowPicture(95,80,50,50,(u8*)gImage_step8); break;
	}
	ui_num++;
	if(ui_num == 8)
		ui_num = 1;
}*/






