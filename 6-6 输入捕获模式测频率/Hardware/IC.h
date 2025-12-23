/* PWM_InputCapture.h */
#ifndef __PWM_INPUTCAPTURE_H
#define __PWM_INPUTCAPTURE_H

#include "stm32f10x.h"

/* 全局变量声明（供其他文件使用） */
extern volatile uint32_t PWM_Frequency;      // 当前频率 (Hz)
extern volatile uint32_t PWM_DutyPermille;   // 当前占空比 (千分比 0~1000)
extern volatile uint32_t PWM_PeriodCount;    // 周期计数值 (调试用)
extern volatile uint32_t PWM_PulseCount;     // 高电平计数值 (调试用)

/* 函数声明 */
void    TIM3_PWMInput_Init(void);            // 初始化 TIM3_CH1 (PA6) PWM输入模式
uint32_t TIM3_GetFrequency(void);            // 获取当前频率，返回 Hz，无信号返回 0

#endif /* __PWM_INPUTCAPTURE_H */