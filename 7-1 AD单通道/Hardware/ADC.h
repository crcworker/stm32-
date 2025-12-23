#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"

/* ==================== ADC 配置相关宏定义 ==================== */
// ADC通道定义（可根据需要修改）
#define ADC_USED_CHANNEL          ADC_Channel_0    // 使用ADC_IN0 (PA0)

// 采样时间选择（可根据精度和速度需求调整）
#define ADC_SAMPLE_TIME           ADC_SampleTime_55Cycles5

// ADC时钟分频（72MHz / 6 = 12MHz，推荐不超过14MHz）
#define ADC_CLOCK_DIV             RCC_PCLK2_Div6

/* ==================== 函数声明 ==================== */

/**
 * @brief  初始化ADC1为单通道单次转换模式（软件触发）
 *         默认使用PA0作为ADC输入通道
 * @param  None
 * @retval None
 */
void ADC1_Single_Init(void);

/**
 * @brief  初始化ADC1为单通道连续转换模式（非扫描，软件启动一次后自动连续）
 *         默认使用PA0作为ADC输入通道
 * @param  None
 * @retval None
 */
void ADC1_Continuous_Init(void);

/**
 * @brief  获取单次ADC转换值（软件触发，阻塞等待直到转换完成）
 * @param  None
 * @retval uint16_t ADC转换结果（12位，范围0~4095，对应0~3.3V）
 */
uint16_t AD_GetValue(void);

/**
 * @brief  获取10次ADC采样的平均值（滑动平均滤波，抗干扰）
 * @param  None
 * @retval uint16_t 平均后的ADC值
 */
uint16_t AD_GetAverageValue(void);

#endif /* __ADC_H */

/**
 * @brief  直接获取当前最新的ADC转换值（连续模式下推荐使用）
 * @retval uint16_t 最新ADC值（0~4095）
 */
uint16_t AD_GetContinuousValue(void)
{
    return ADC_GetConversionValue(ADC1);  // 直接读取即可，始终是最新值
}