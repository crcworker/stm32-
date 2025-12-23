#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"      // STM32F1系列标准外设库头文件

extern uint16_t AD_Value[4];
/* ==================== ADC 配置相关宏定义 ==================== */
// 可根据实际硬件连接修改这些宏，便于统一管理配置
#define ADC_USED_CHANNEL    ADC_Channel_0          // 默认使用通道（PA0 → ADC_IN0）
#define ADC_SAMPLE_TIME     ADC_SampleTime_55Cycles5 // 采样时间（越长精度越高，速度越慢）
#define ADC_CLOCK_DIV       RCC_PCLK2_Div6         // ADC时钟分频：72MHz / 6 = 12MHz（推荐12~14MHz）

/* ==================== 函数声明 ==================== */

/**
 * @brief  初始化ADC1为单通道单次转换模式（软件触发、非扫描）
 *         默认使用PA0作为输入通道
 * @param  None
 * @retval None
 * @note   适用于偶尔采样或需要精确控制每次转换的场景
 */
void ADC1_Single_Init(void);

/**
 * @brief  初始化ADC1为单通道连续转换模式（软件启动一次后自动连续、非扫描）
 *         默认使用PA0作为输入通道
 * @param  None
 * @retval None
 * @note   适用于需要实时获取最新值的场景（如实时监测）
 */
void ADC1_Continuous_Init(void);

/**
 * @brief  获取单次ADC转换值（软件触发，阻塞等待）
 * @param  None
 * @retval uint16_t ADC转换结果（12位，0~4095）
 * @note   必须在单次模式（ADC1_Single_Init 初始化后）使用
 */
uint16_t AD_GetValue(void);

/**
 * @brief  获取多次采样的滑动平均值（简单数字滤波，抑制噪声和跳变）
 * @param  None
 * @retval uint16_t 平均后的ADC值（当前实现为20次平均）
 * @note   每次调用会进行多次完整转换，适合需要稳定显示的场景
 */
uint16_t AD_GetAverageValue(void);

/**
 * @brief  直接获取当前最新的ADC转换值（无需触发和等待）
 * @param  None
 * @retval uint16_t 最新ADC值（0~4095）
 * @note   仅适用于连续转换模式（ADC1_Continuous_Init 初始化后）
 *         数据寄存器始终保存最新转换结果
 */
uint16_t AD_GetContinuousValue(void);

/**
 * @brief  对指定通道进行一次单次转换并返回结果（手动切换通道）
 * @param  channel 要转换的通道号（如 ADC_Channel_0 ~ ADC_Channel_3）
 * @retval uint16_t 该通道的ADC转换结果（0~4095）
 * @note   必须在非扫描模式下使用（NbrOfChannel=1）
 *         每次调用会动态配置通道并完成一次完整转换
 */
void AD_GetSingleChannelValue(void);

/**
 * @brief  依次采样PA0~PA3四个通道的值（手动切换通道方式）
 * @param  buffer 指向长度至少为4的uint16_t数组，用于存储结果
 *         buffer[0] ~ buffer[3] 分别对应 PA0~PA3 的ADC值
 * @retval None
 * @note   适用于STM32F1系列多通道采样，避免扫描模式数据覆盖问题
 *         内部调用 AD_GetSingleChannelValue 实现
 */
void AD_GetMultiChannelValue(uint16_t *buffer);

#endif /* __ADC_H */