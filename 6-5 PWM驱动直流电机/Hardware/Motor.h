#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"  // 根据实际使用的STM32系列调整头文件

/* 电机方向定义 */
#define MOTOR_DIR_FORWARD   1   // 正转
#define MOTOR_DIR_BACKWARD -1   // 反转
#define MOTOR_DIR_STOP      0   // 停止

/* 函数声明 */

/**
  * @brief  初始化电机控制相关硬件（GPIO、PWM定时器等）
  * @param  无
  * @retval 无
  */
void Motor_Init(void);

/**
  * @brief  设置电机速度和方向
  * @param  Speed: 速度值（-100~100）
  *         - 正数: 正转，数值越大速度越快
  *         - 负数: 反转，数值越小速度越快
  *         - 0: 停止
  * @retval 无
  */
void Motor_SetSpeed(int8_t Speed);

#endif /* __MOTOR_H */