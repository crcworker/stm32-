#ifndef __COUNTSENSOR_H
#define __COUNTSENSOR_H

#include "stm32f10x.h"                  // STM32F10x标准外设库

/* 传感器初始化函数声明 */
void CountSensor_Init(void);            // 计数器传感器初始化函数
uint16_t CountSensor_Get(void);

#endif /* __COUNTSENSOR_H */