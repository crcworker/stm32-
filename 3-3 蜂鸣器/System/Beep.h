#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f10x.h"         // STM32标准库头文件
#include "stm32f10x_gpio.h"    // GPIO操作函数

/**
  * @brief  蜂鸣器初始化函数（需在main中提前调用）
  */
void Beep_Init(void);

/**
  * @brief  控制蜂鸣器鸣叫指定时长
  * @param  duration_ms: 蜂鸣器鸣叫的持续时间（单位：毫秒）
  */
void Beep(uint32_t duration_ms);

#endif /* __BEEP_H */