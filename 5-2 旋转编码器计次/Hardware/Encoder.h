#ifndef __ENCODER_H
#define __ENCODER_H

#include "stm32f10x.h"

// 函数原型
void Encoder_Init(void);
int16_t Encoder_Get(void);

// 如果需要在其他文件中访问 Encoder_Count，则取消下面这行的注释
// extern int16_t Encoder_Count;

#endif // __ENCODER_H