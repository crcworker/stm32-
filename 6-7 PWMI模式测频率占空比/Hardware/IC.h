// tim3_pwm_input.h
#ifndef __TIM3_PWM_INPUT_H
#define __TIM3_PWM_INPUT_H

#include "stm32f10x.h"

#define TIMER_CLK_HZ 1000000UL   // 1MHz计数 → 1μs/tick

// 你自己实际写的三个函数

void TIM3_PWMInput_Init(void);

uint32_t TIM3_GetFrequency(void);

/* 占空比：当前返回的是百分比×100（即最大10000左右） */
/* 当前配置下内部使用的是 (CCR2+1)*100 / CCR1 */
uint32_t TIM3_GetDuty(void);

#endif