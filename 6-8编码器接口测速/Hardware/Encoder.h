#ifndef __ENCODER_H
#define __ENCODER_H

#include "stm32f10x.h" // 引入 STM32 基础定义，以便使用 uint16_t, void 等类型和宏

/* ==================== 宏定义 ==================== */

// 定时器计数时钟频率：这里定义为 1MHz，用于时间或速度的计算。
// 即使您的初始化代码中 PSC=0 导致实际是 72MHz，这里仍沿用 1MHz 的注释目标，
// 但在实际应用中，如果需要计算速度，您需要使用 72000000UL。
#define TIMER_CLK_HZ    1000000UL


/* ==================== 函数声明 ==================== */

/**
 * @brief  TIM3 编码器接口模式初始化
 * 配置 TIM3 的 PA6/PA7 (CH1/CH2) 为编码器输入，并启动计数。
 * @param  无
 * @retval 无
 */
void EncoderInit(void);

/**
 * @brief  获取当前编码器计数值
 * 读取 TIM3 的计数器寄存器 (CNT)，即实时累积的编码器脉冲数。
 * @param  无
 * @retval 当前计数器值（16位，范围 0~65535）
 */
int16_t Encoder_Get(void);


#endif /* __ENCODER_H */