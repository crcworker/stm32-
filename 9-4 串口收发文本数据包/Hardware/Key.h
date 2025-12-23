#ifndef __KEY_H
#define __KEY_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f10x.h"  // 包含标准库类型定义（如uint8_t）

/* 函数声明 ----------------------------------*/
void Key_Init(void);      // 按键GPIO初始化（PB1和PB11）
uint8_t Key_GetNum(void); // 获取按键编号（返回值：0无按下，1=PB1按下，2=PB11按下）

#ifdef __cplusplus
}
#endif

#endif /* __KEY_H */