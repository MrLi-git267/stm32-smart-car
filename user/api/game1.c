#include "game1.h"
#include "delay.h"
#include "key.h"
#include "lcd.h"

/********************* 游戏参数配置（优化后） *********************/
// LCD分辨率
#define LCD_WIDTH  128
#define LCD_HEIGHT 160

// 恐龙参数（优化跳跃高度）
#define DINOSAUR_WIDTH  16
#define DINOSAUR_HEIGHT 20
#define DINOSAUR_X      10    // 恐龙固定X坐标
int dinosaur_y = LCD_HEIGHT - DINOSAUR_HEIGHT - 5; // 恐龙初始Y坐标
int dinosaur_vy = 0;         // 恐龙垂直速度
#define JUMP_FORCE     -12    // 增大跳跃初速度（从-8改为-12，高度提升）
#define GRAVITY        1      // 重力保持不变，保证下落流畅
_Bool is_jumping = 0;        // 跳跃状态标记

#define KEY_GPIO_PORT  GPIOA
#define KEY_PIN        GPIO_Pin_0

// 障碍物参数
#define OBSTACLE_HEIGHT 15
#define OBSTACLE_MIN_WIDTH  8
#define OBSTACLE_MAX_WIDTH  12
int obstacle_x = LCD_WIDTH;  // 障碍物初始X坐标
int obstacle_width;          // 障碍物随机宽度
#define OBSTACLE_SPEED   2    // 障碍物移动速度

// 游戏状态
typedef enum {
    GAME_READY,   // 游戏准备
    GAME_RUNNING, // 游戏运行
    GAME_OVER,    // 游戏结束
    GAME_PAUSE    // 新增：游戏暂停
} Game_State;
Game_State game_state = GAME_READY;

// 按键状态（非阻塞检测用）
typedef enum {
    KEY_IDLE,
    KEY_PRESSED,
    KEY_RELEASED
} Key_State;
Key_State key_state = KEY_IDLE;

// 增加：上次绘制的位置和宽度记录
static int last_obstacle_x = LCD_WIDTH;
static int last_obstacle_width = 0;
/********************* 基础绘图函数（优化防闪烁） *********************/
// 绘制填充矩形（保留）
void LCD_DrawFillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    uint16_t i, j;
    for(i=x; i<x+w; i++)
    {
        for(j=y; j<y+h; j++)
        {
            LCD_DrawPoint(i, j, color); // 已实现的画点函数
        }
    }
}

// 优化：恐龙绘制（仅刷新变化区域，减少擦除）
// 保存上一帧坐标，只擦除旧位置，避免重复擦除背景
static int last_dinosaur_y = LCD_HEIGHT - DINOSAUR_HEIGHT - 5;
void Draw_Dinosaur(void)
{
    // 1. 仅擦除恐龙上一帧的位置（而非全屏）
    if(last_dinosaur_y != dinosaur_y)
    {
        LCD_DrawFillRect(DINOSAUR_X, last_dinosaur_y, DINOSAUR_WIDTH, DINOSAUR_HEIGHT, 0xFFFF);
    }
    // 2. 绘制新位置恐龙
    LCD_DrawFillRect(DINOSAUR_X, dinosaur_y, DINOSAUR_WIDTH, DINOSAUR_HEIGHT, 0x0000);
    // 3. 更新上一帧坐标
    last_dinosaur_y = dinosaur_y;
}

// 优化：障碍物绘制（解决闪烁和残留问题）
void Draw_Obstacle(void)
{
    int obstacle_y = LCD_HEIGHT - OBSTACLE_HEIGHT - 5;
    
    // 1. 擦除上一帧的障碍物完整区域
    if(last_obstacle_x != obstacle_x || last_obstacle_width != obstacle_width)
    {
        // 确保擦除整个上一帧的障碍物区域
        int erase_x = last_obstacle_x;
        int erase_width = last_obstacle_width;
        
        // 如果上一帧位置超出屏幕，调整为屏幕内
        if(erase_x < 0)
        {
            erase_width += erase_x;  // 减少宽度
            erase_x = 0;            // 从屏幕边缘开始
        }
        
        // 只擦除屏幕内的部分
        if(erase_x < LCD_WIDTH && erase_width > 0)
        {
            // 限制擦除宽度不超出屏幕
            if(erase_x + erase_width > LCD_WIDTH)
            {
                erase_width = LCD_WIDTH - erase_x;
            }
            
            LCD_DrawFillRect(erase_x, obstacle_y, erase_width, OBSTACLE_HEIGHT, 0xFFFF);
        }
    }
    
    // 2. 绘制新位置障碍物（只绘制屏幕内的部分）
    if(obstacle_x < LCD_WIDTH)  // 障碍物在屏幕内
    {
        int draw_width = obstacle_width;
        int draw_x = obstacle_x;
        
        // 如果障碍物部分超出屏幕右侧，只绘制屏幕内部分
        if(draw_x + draw_width > LCD_WIDTH)
        {
            draw_width = LCD_WIDTH - draw_x;
        }
        
        // 如果障碍物在屏幕左侧开始，正常绘制
        if(draw_width > 0 && draw_x >= 0)
        {
            LCD_DrawFillRect(draw_x, obstacle_y, draw_width, OBSTACLE_HEIGHT, 0xF800);
        }
    }
    
    // 3. 更新上一帧坐标和宽度
    last_obstacle_x = obstacle_x;
    last_obstacle_width = obstacle_width;
}

// 生成随机障碍物宽度
void Generate_Obstacle(void)
{
    // 先擦除旧的障碍物残留
    if(last_obstacle_x < LCD_WIDTH && last_obstacle_width > 0)
    {
        LCD_DrawFillRect(last_obstacle_x, LCD_HEIGHT - OBSTACLE_HEIGHT - 5, 
                         last_obstacle_width, OBSTACLE_HEIGHT, 0xFFFF);
    }
    
    // 生成新的障碍物参数
    obstacle_width = OBSTACLE_MIN_WIDTH + (SysTick->VAL % (OBSTACLE_MAX_WIDTH - OBSTACLE_MIN_WIDTH + 1));
    obstacle_x = LCD_WIDTH;
    
    // 重置上一帧记录
    last_obstacle_x = LCD_WIDTH;
    last_obstacle_width = 0;
}

/********************* 非阻塞式按键检测 *********************/
Key_State KEY_Check_NonBlock(void)
{
    static uint8_t key_stable = 0; // 按键稳定标记
    Key_State ret = KEY_IDLE;
    
    // 检测按键是否按下（无delay，仅电平检测）
    if(KEY_GPIO_PORT->IDR & KEY_PIN) // 假设按键未按下时为高电平
    {
        key_stable = 0;
        key_state = KEY_IDLE;
    }
    else
    {
        key_stable++;
        // 按键稳定按下（消抖，无阻塞延时，靠循环计数）
        if(key_stable >= 5) // 约100ms消抖
        {
            if(key_state == KEY_IDLE)
            {
                key_state = KEY_PRESSED;
                ret = KEY_PRESSED;
            }
            key_stable = 5; // 防止溢出
        }
    }
    
    // 按键释放检测
    if(key_state == KEY_PRESSED && (KEY_GPIO_PORT->IDR & KEY_PIN))
    {
        key_state = KEY_RELEASED;
        ret = KEY_RELEASED;
        key_stable = 0;
    }
    
    return ret;
}

/********************* 碰撞检测 *********************/
_Bool Check_Collision(void)
{
    // 检测恐龙与障碍物的矩形重叠
    if( (DINOSAUR_X + DINOSAUR_WIDTH > obstacle_x) && (DINOSAUR_X < obstacle_x + obstacle_width) )
    {
        if( (dinosaur_y + DINOSAUR_HEIGHT > LCD_HEIGHT - OBSTACLE_HEIGHT - 5) )
        {
            return 1; // 碰撞发生
        }
    }
    return 0; // 无碰撞
}

/********************* 游戏逻辑更新 *********************/
void Game_Update(void)
{
    Key_State key = KEY_Check_NonBlock();
    
    // 游戏准备状态：按任意键开始
    if(game_state == GAME_READY)
    {
        if(key == KEY_PRESSED)
        {
            game_state = GAME_RUNNING;
            Generate_Obstacle(); // 生成第一个障碍物
            LCD_Fill(0,0,LCD_WIDTH,LCD_HEIGHT,0xFFFF);   // 清屏
        }
        return;
    }
    
    // 游戏结束状态：按任意键重启
    if(game_state == GAME_OVER)
    {
        if(key == KEY_PRESSED)
        {
            // 重置游戏参数
            dinosaur_y = LCD_HEIGHT - DINOSAUR_HEIGHT - 5;
            last_dinosaur_y = dinosaur_y;
            dinosaur_vy = 0;
            is_jumping = 0;
            
            // 重置障碍物参数
            obstacle_x = LCD_WIDTH;
            last_obstacle_x = LCD_WIDTH;
            last_obstacle_width = 0;
            
            Generate_Obstacle();
            game_state = GAME_READY;
            LCD_Fill(0,0,LCD_WIDTH,LCD_HEIGHT,0xFFFF); // 清屏
        }
        return;
    }
    
    // 游戏暂停状态
    if(game_state == GAME_PAUSE)
    {
        if(key == KEY_PRESSED)
        {
            game_state = GAME_RUNNING; // 按按键继续游戏
        }
        return;
    }
    
    // 游戏运行状态
    if(game_state == GAME_RUNNING)
    {
        // 1. 按键处理
        if(key == KEY_PRESSED)
        {
            // 跳跃逻辑：仅在未跳跃时触发
            if(!is_jumping)
            {
                dinosaur_vy = JUMP_FORCE;
                is_jumping = 1;
            }
        }
        // 长按检测：按键持续按下时暂停
        else if(key_state == KEY_PRESSED)
        {
            game_state = GAME_PAUSE;
            return;
        }
        
        // 2. 更新恐龙位置
        dinosaur_y += dinosaur_vy;
        dinosaur_vy += GRAVITY;
        
        // 落地检测
        if(dinosaur_y >= LCD_HEIGHT - DINOSAUR_HEIGHT - 5)
        {
            dinosaur_y = LCD_HEIGHT - DINOSAUR_HEIGHT - 5;
            dinosaur_vy = 0;
            is_jumping = 0;
        }
        Draw_Dinosaur();
        
        // 3. 更新障碍物位置
        int old_obstacle_x = obstacle_x;
        obstacle_x -= OBSTACLE_SPEED;
        
        // 障碍物完全移出屏幕则生成新的
        if(obstacle_x + obstacle_width <= 0)
        {
            // 确保完全擦除旧的障碍物
            if(old_obstacle_x > 0 && old_obstacle_x < LCD_WIDTH)
            {
                int erase_x = (old_obstacle_x > 0) ? old_obstacle_x : 0;
                int erase_width = (old_obstacle_x + obstacle_width > LCD_WIDTH) ? 
                                 LCD_WIDTH - old_obstacle_x : obstacle_width;
                
                if(erase_width > 0)
                {
                    LCD_DrawFillRect(erase_x, LCD_HEIGHT - OBSTACLE_HEIGHT - 5, 
                                     erase_width, OBSTACLE_HEIGHT, 0xFFFF);
                }
            }
            
            Generate_Obstacle();
        }
        else
        {
            Draw_Obstacle();
        }
        
        // 4. 碰撞检测
        if(Check_Collision())
        {
            game_state = GAME_OVER;
        }
    }
}

/********************* 游戏主函数 *********************/
void Dinosaur_Game(void)
{
    // 初始化游戏界面
    LCD_Fill(0,0,LCD_WIDTH,LCD_HEIGHT,0xFFFF); // 白色背景
    
    // 重置所有位置记录
    dinosaur_y = LCD_HEIGHT - DINOSAUR_HEIGHT - 5;
    last_dinosaur_y = dinosaur_y;
    obstacle_x = LCD_WIDTH;
    last_obstacle_x = LCD_WIDTH;
    last_obstacle_width = 0;
    
    // 游戏主循环
    while(1)
    {
        Game_Update();
        Delay_ms(20); // 帧率控制
    }
}
