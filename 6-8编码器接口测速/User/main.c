#include "stm32f10x.h"      // 包含 STM32F10x 系列标准外设库基础头文件（Device header）
#include "Delay.h"          // 延时功能库
#include "Beep.h"           // 蜂鸣器功能库
#include "LED.h"            // LED 控制库
#include "Key.h"            // 按键输入功能库
#include "OLED.h"           // OLED 显示屏驱动库
#include "Timer.h"          // 定时器 TIM2 功能库（用于定时采集速度）
#include "Encoder.h"        // 编码器 TIM3 功能库（用于脉冲计数）

// 全局变量 Speed，用于存储定时器周期内采集到的编码器速度（增量）
// 该变量由 TIM2_IRQHandler (中断服务函数) 更新，并在 main 循环中显示。
int16_t Speed;


int main() {
	
    // 1. 系统及外设初始化
	OLED_Init();            // 初始化 OLED 显示屏驱动

    // 2. 核心功能初始化
	// 初始化 TIM2，配置其为 1.0 秒（根据您的配置）周期性中断，作为速度测量的“秒表”。
	Timer_Init();           
    
    // 初始化 TIM3，配置其为编码器模式，用于实时计数编码器 A/B 相的脉冲数。
	EncoderInit();
	// 3. 显示初始化信息
	// 在 OLED 屏幕的第 1 行第 1 列显示静态文本 "Speed:"
	OLED_ShowString(1, 1, "Speed:");

	// 4. 主循环：持续显示瞬时速度
	while(1)
	{
        // 调用 OLED_ShowSignedNum() 函数，显示全局变量 Speed 的当前值。
        // Speed 的值由 TIM2_IRQHandler (每 1.0 秒) 周期性更新。
        // Length = 5 表示显示 5 位带符号的数字。
		OLED_ShowSignedNum(1, 7, Speed, 5);
			
	}
}