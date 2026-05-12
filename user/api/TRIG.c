#include "TRIG.h"
#include "delay.h"
#include "motor.h"

void TRIG_Config(void)
{
	// ECHO
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure = {0};
   GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
   GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
   GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
   GPIO_Init(GPIOC, &GPIO_InitStructure);
	// TRIG
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
   GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
   GPIO_Init(GPIOB, &GPIO_InitStructure);
	
}

volatile float Len=0;
void EXTI9_5_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line6) != RESET)
  {
		if(ECHO == 1) 
		{
				TIM_SetCounter(TIM2, 0);
				TIM_Cmd(TIM2, ENABLE);
		}
		else 
		{
				uint16_t Time_Cnt = TIM_GetCounter(TIM2);
				TIM_Cmd(TIM2, DISABLE);
				Len = (Time_Cnt * 0.34f) / 2.0f;
		}
		EXTI_ClearITPendingBit(EXTI_Line6);
  }
}

void Trig_Set(void)
{
	TRIG(0);
	TRIG(1);
	Delay_us(15);
	TRIG(0);
}



void Dodge(void)
{
	Trig_Set();    
    // 等待测距完成（可选：根据定时器频率调整延时，如等待50ms）
    Delay_ms(50);  
    
	Trig_Set();
	if(Len<200)
	{
		LF_Con(-600);RF_Con(-600);
		LB_Con(-600);RB_Con(-600);
	}
	else if((Len>=200)&&(Len<400))
	{
		LF_Con(800);RF_Con(-800);
		LB_Con(800);RB_Con(-800);
	}
	else
	{
		LF_Con(800);RF_Con(800);
		LB_Con(800);RB_Con(800);
	}
    Sr04_Time = 0;
}







// 距离阈值定义（可根据小车实际速度/超声波量程调整）
/*#define SAFE_DIST     50.0f    // 安全距离：>50cm 全速前进
#define WARN_DIST     30.0f    // 预警距离：30~50cm 减速前进
#define DANGER_DIST   15.0f    // 危险距离：15~30cm 后退+转向
#define EMERG_DIST    10.0f    // 紧急距离：<10cm 紧急后退+大角度转向

// 延时参数（根据小车电机转速/重量调整）
#define DELAY_STOP    100      // 停止缓冲延时(ms)
#define DELAY_BACK    300      // 普通后退延时(ms)
#define DELAY_BACK_EMERG 500   // 紧急后退延时(ms)
#define DELAY_TURN    600      // 普通转向延时(ms)
#define DELAY_TURN_EMERG 800   // 紧急转向延时(ms)

// 电机速度定义
#define SPEED_FULL    600      // 全速前进
#define SPEED_LOW     300      // 低速前进
#define SPEED_BACK    400      // 后退速度
#define SPEED_TURN    250      // 转向速度

// 核心避障函数
void Dodge(void)
{
    // 1. 防抖测距：多次采样取有效值，避免单次误判
    float stable_len = 0.0f;
    int valid_sample = 0;
    for(int i = 0; i < 3; i++)  // 采样3次
    {
        Trig_Set();             // 触发超声波
        Delay_ms(30);           // 等待测距完成（超声波响应时间约20-30ms）
        
        // 过滤无效值（排除0/超量程值）
        if(Len > 0 && Len < 500)
        {
            stable_len += Len;
            valid_sample++;
        }
        Delay_ms(10);           // 采样间隔
    }
    // 计算有效值平均值（无有效值则默认安全）
    stable_len = (valid_sample > 0) ? (stable_len / valid_sample) : SAFE_DIST;

    // 2. 分级执行避障动作
    if(stable_len > SAFE_DIST)
    {
        // 安全区：全速前进
        LF_Con(SPEED_FULL);
        RF_Con(SPEED_FULL);
        LB_Con(SPEED_FULL);
        RB_Con(SPEED_FULL);
    }
    else if(stable_len > WARN_DIST)
    {
        // 预警区：减速前进，预留反应时间
        LF_Con(SPEED_LOW);
        RF_Con(SPEED_LOW);
        LB_Con(SPEED_LOW);
        RB_Con(SPEED_LOW);
    }
    else if(stable_len > DANGER_DIST)
    {
        // 危险区：先停止→后退→左转→停止（避开障碍）
        // 步骤1：紧急停止，抵消惯性
        LF_Con(0);
        RF_Con(0);
        LB_Con(0);
        RB_Con(0);
        Delay_ms(DELAY_STOP);

        // 步骤2：后退远离障碍物
        LF_Con(-SPEED_BACK);
        RF_Con(-SPEED_BACK);
        LB_Con(-SPEED_BACK);
        RB_Con(-SPEED_BACK);
        Delay_ms(DELAY_BACK);

        // 步骤3：停止后退，准备转向
        LF_Con(0);
        RF_Con(0);
        LB_Con(0);
        RB_Con(0);
        Delay_ms(50);

        // 步骤4：原地左转（也可改为右转，或交替转向）
        LF_Con(-SPEED_TURN);  // 左前轮反转
        RF_Con(SPEED_TURN);   // 右前轮正转
        LB_Con(-SPEED_TURN);  // 左后轮反转
        RB_Con(SPEED_TURN);   // 右后轮正转
        Delay_ms(DELAY_TURN);

        // 步骤5：转向完成后停止，重新测距
        LF_Con(0);
        RF_Con(0);
        LB_Con(0);
        RB_Con(0);
    }
    else
    {
        // 紧急区（≤15cm，含<10cm）：加大后退/转向幅度，避免直接撞击
        // 步骤1：立即停止
        LF_Con(0);
        RF_Con(0);
        LB_Con(0);
        RB_Con(0);
        Delay_ms(DELAY_STOP);

        // 步骤2：更长距离后退
        LF_Con(-SPEED_BACK);
        RF_Con(-SPEED_BACK);
        LB_Con(-SPEED_BACK);
        RB_Con(-SPEED_BACK);
        Delay_ms(DELAY_BACK_EMERG);

        // 步骤3：停止后退
        LF_Con(0);
        RF_Con(0);
        LB_Con(0);
        RB_Con(0);
        Delay_ms(50);

        // 步骤4：更大角度转向
        LF_Con(-SPEED_TURN);
        RF_Con(SPEED_TURN);
        LB_Con(-SPEED_TURN);
        RB_Con(SPEED_TURN);
        Delay_ms(DELAY_TURN_EMERG);

        // 步骤5：转向完成后停止
        LF_Con(0);
        RF_Con(0);
        LB_Con(0);
        RB_Con(0);
    }
}*/




/*float Get_Lenth(void)
{
	uint16_t Cnt=0;
	TRIG(0);
	TRIG(1);
	Delay_us(15);
	TRIG(0);
	while(ECHO==0){}
	while(ECHO==1)
	{
		delay_1us();
		Cnt++;
	}
	float Len=((Cnt*0.034)/2)*1.8;
	return Len;
}*/




