#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h" // 引入必要的头文件，以确保 uint16_t 等类型被识别

// 初始化函数
void PWM_Init(void);

// === 占空比设置函数 ===
void TIM2_PWM_SetCompare1(uint16_t Compare);
void TIM2_PWM_SetCompare2(uint16_t Compare);

// === 频率/周期控制函数 ===

/**
 * @brief 设置TIM2定时器的预分频器（PSC）值，用于控制PWM频率。
 * @param Prescaler: 新的预分频系数 N (实际写入寄存器的是 N-1)
 */
void PWM_SetPrescaler(uint16_t Prescaler);

/**
 * @brief 设置TIM2定时器的自动重装载值（ARR），用于控制PWM周期和分辨率。
 * @param Period: 新的周期值 N (实际写入寄存器的是 N-1)
 */
void PWM_SetPeriod(uint16_t Period);


#endif // __PWM_H