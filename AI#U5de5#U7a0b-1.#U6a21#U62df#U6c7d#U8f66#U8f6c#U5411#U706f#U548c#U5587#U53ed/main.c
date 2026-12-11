/*
 * 项目名称：模拟汽车转向灯和喇叭
 * 单片机型号：AT89C51
 * 晶振频率：12MHz
 * 
 * 功能说明：
 *   1. 左转灯：按下左转开关，左侧LED闪烁（约500ms间隔）
 *   2. 右转灯：按下右转开关，右侧LED闪烁（约500ms间隔）
 *   3. 双闪灯：按下双闪开关，左右LED同时闪烁
 *   4. 喇叭：按下喇叭开关，蜂鸣器持续响
 *   优先级：双闪 > 左转/右转
 *
 * 引脚分配：
 *   P1.0 - 左转向灯LED（低电平点亮）
 *   P1.1 - 右转向灯LED（低电平点亮）
 *   P1.2 - 喇叭蜂鸣器（高电平驱动）
 *   P3.2 - 左转开关（低电平有效）
 *   P3.3 - 右转开关（低电平有效）
 *   P3.4 - 双闪开关（低电平有效）
 *   P3.5 - 喇叭开关（低电平有效）
 *
 * 文件归属：Keil工程文件
 */

#include <reg51.h>

/* ============ 引脚定义 ============ */
/* 输出引脚 */
sbit LEFT_LED   = P1^0;   // 左转向灯LED
sbit RIGHT_LED  = P1^1;   // 右转向灯LED
sbit BUZZER     = P1^2;   // 喇叭蜂鸣器

/* 输入引脚（开关） */
sbit SW_LEFT    = P3^2;   // 左转开关
sbit SW_RIGHT   = P3^3;   // 右转开关
sbit SW_HAZARD  = P3^4;   // 双闪开关
sbit SW_HORN    = P3^5;   // 喇叭开关

/* ============ 全局变量 ============ */
unsigned char blink_flag = 0;    // 闪烁标志（0灭1亮）
unsigned int  timer_count = 0;   // 定时器计数

/* ============ 延时函数 ============ */
/* 软件消抖延时 约10ms @12MHz */
void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 120; j++);
}

/* ============ 定时器0初始化 ============ */
/* 定时器0工作在模式1（16位），50ms定时中断 */
/* 12MHz晶振，机器周期1us，50000次 = 50ms */
void Timer0_Init(void)
{
    TMOD &= 0xF0;          // 清除定时器0控制位
    TMOD |= 0x01;          // 设置定时器0为模式1（16位定时器）
    TH0 = (65536 - 50000) / 256;   // 装初值 50ms
    TL0 = (65536 - 50000) % 256;
    EA  = 1;               // 开总中断
    ET0 = 1;               // 开定时器0中断
    TR0 = 1;               // 启动定时器0
}

/* ============ 定时器0中断服务函数 ============ */
/* 每50ms进入一次，计数10次（500ms）翻转一次闪烁标志 */
void Timer0_ISR(void) interrupt 1
{
    TH0 = (65536 - 50000) / 256;   // 重装初值
    TL0 = (65536 - 50000) % 256;
    
    timer_count++;
    if(timer_count >= 10)   // 500ms到达
    {
        timer_count = 0;
        blink_flag = ~blink_flag;  // 翻转闪烁标志
    }
}

/* ============ 主函数 ============ */
void main(void)
{
    /* 状态标志 */
    unsigned char left_on  = 0;   // 左转状态
    unsigned char right_on = 0;   // 右转状态
    unsigned char hazard_on = 0;  // 双闪状态
    unsigned char horn_on  = 0;   // 喇叭状态
    
    /* 初始化 */
    Timer0_Init();
    LEFT_LED  = 1;   // LED熄灭（低电平点亮）
    RIGHT_LED = 1;
    BUZZER    = 0;   // 蜂鸣器关闭（高电平驱动）
    
    while(1)
    {
        /* ---- 检测双闪开关 ---- */
        if(SW_HAZARD == 0)
        {
            delay_ms(10);
            if(SW_HAZARD == 0)
            {
                while(SW_HAZARD == 0);  // 等待释放
                hazard_on = ~hazard_on; // 双闪状态翻转（自锁）
            }
        }
        
        /* ---- 检测左转开关 ---- */
        if(SW_LEFT == 0)
        {
            delay_ms(10);
            if(SW_LEFT == 0)
            {
                while(SW_LEFT == 0);
                left_on = ~left_on;    // 左转状态翻转（自锁）
                if(left_on) hazard_on = 0;  // 开启左转时关闭双闪
            }
        }
        
        /* ---- 检测右转开关 ---- */
        if(SW_RIGHT == 0)
        {
            delay_ms(10);
            if(SW_RIGHT == 0)
            {
                while(SW_RIGHT == 0);
                right_on = ~right_on;  // 右转状态翻转（自锁）
                if(right_on) hazard_on = 0;  // 开启右转时关闭双闪
            }
        }
        
        /* ---- 检测喇叭开关 ---- */
        if(SW_HORN == 0)
        {
            delay_ms(10);
            if(SW_HORN == 0)
            {
                while(SW_HORN == 0);
                horn_on = ~horn_on;    // 喇叭状态翻转（自锁）
            }
        }
        
        /* ---- 输出控制 ---- */
        /* 双闪优先：双闪开启时，左右同时闪烁 */
        if(hazard_on)
        {
            if(blink_flag)
            {
                LEFT_LED  = 0;  // 点亮
                RIGHT_LED = 0;
            }
            else
            {
                LEFT_LED  = 1;  // 熄灭
                RIGHT_LED = 1;
            }
        }
        else
        {
            /* 左转控制 */
            if(left_on)
            {
                LEFT_LED = blink_flag ? 0 : 1;
            }
            else
            {
                LEFT_LED = 1;   // 关闭
            }
            
            /* 右转控制 */
            if(right_on)
            {
                RIGHT_LED = blink_flag ? 0 : 1;
            }
            else
            {
                RIGHT_LED = 1;  // 关闭
            }
        }
        
        /* 喇叭控制 */
        BUZZER = horn_on ? 1 : 0;
    }
}
