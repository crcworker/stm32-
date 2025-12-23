#include "stm32f10x.h" // Device header

/**
 * @brief  初始化ADC1为单通道单次转换模式（软件触发）
 *         使用通道：PA0 (ADC_Channel_0)
 */
void ADC1_Single_Init(void) 
{
    /* ==================== 1. 开启外设时钟 ==================== */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    
    // ADC时钟配置：72MHz / 6 = 12MHz（不超过14MHz）
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    /* ==================== 2. 配置GPIO为模拟输入模式 ==================== */
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // GPIO 配置说明：
    // GPIO_Mode_AIN      : 模拟输入模式（必须用于ADC输入）
    // GPIO_Speed         : 模拟模式下速度设置无效，可任意填写
    // GPIO_Pin_0         : PA0 对应 ADC_Channel_0
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ==================== 3. 配置ADC常规通道 ==================== */
    // 通道0，序列排位1，采样时间55.5周期（可根据需要调整）
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);

    /* ==================== 4. 配置ADC基本参数 ==================== */
    ADC_InitTypeDef ADC_InitStructure;
    
    // ADC_InitStructure 配置说明：
    // ADC_Mode_Independent            : 独立模式
    // ADC_ScanConvMode = DISABLE      : 单通道，不扫描
    // ADC_ContinuousConvMode = DISABLE: 单次转换
    // ADC_ExternalTrigConv_None       : 软件触发
    // ADC_DataAlign_Right             : 数据右对齐（12位在低位）
    // ADC_NbrOfChannel = 1            : 常规通道数量为1
    ADC_InitStructure.ADC_Mode               = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode       = DISABLE;
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
    ADC_InitStructure.ADC_ExternalTrigConv    = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign          = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel       = 1;
    
    ADC_Init(ADC1, &ADC_InitStructure);

    /* ==================== 5. 使能ADC ==================== */
    ADC_Cmd(ADC1, ENABLE);

    /* ==================== 6. ADC校准 ==================== */
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));
    
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));
}

void ADC1_Continuous_Init(void) 
{
    /* ==================== 1. 开启外设时钟 ==================== */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    
    // ADC时钟：72MHz / 6 = 12MHz（推荐不超过14MHz）
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    /* ==================== 2. 配置GPIO为模拟输入模式 ==================== */
    GPIO_InitTypeDef GPIO_InitStructure;
    
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0;      // PA0 -> ADC_IN0
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ==================== 3. 配置ADC常规通道 ==================== */
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);

    /* ==================== 4. 配置ADC基本参数 ==================== */
    ADC_InitTypeDef ADC_InitStructure;
    
    ADC_InitStructure.ADC_Mode               = ADC_Mode_Independent;         // 独立模式
    ADC_InitStructure.ADC_ScanConvMode       = DISABLE;                     // 关闭扫描（单通道）
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;                      // 开启连续转换！！！
    ADC_InitStructure.ADC_ExternalTrigConv    = ADC_ExternalTrigConv_None;  // 软件触发（仅启动一次）
    ADC_InitStructure.ADC_DataAlign          = ADC_DataAlign_Right;         // 右对齐
    ADC_InitStructure.ADC_NbrOfChannel       = 1;                           // 1个通道
    
    ADC_Init(ADC1, &ADC_InitStructure);

    /* ==================== 5. 使能ADC ==================== */
    ADC_Cmd(ADC1, ENABLE);

    /* ==================== 6. ADC校准 ==================== */
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));
    
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));

    /* ==================== 7. 软件启动第一次转换（之后自动连续） ==================== */
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

/**
 * @brief  获取单次ADC转换值（软件触发，阻塞式）
 * @retval ADC转换结果（12位，范围0~4095）
 */
uint16_t AD_GetValue(void)
{
    // 软件触发一次转换
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
    
    // 等待转换完成（EOC标志置位）
    while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
    
    // 返回转换结果
    return ADC_GetConversionValue(ADC1);
}

/* ==================== 滑动平均滤波（10次） ==================== */
uint16_t AD_GetAverageValue(void)
{
    uint32_t sum = 0;
    uint8_t i;
    
    for(i = 0; i < 20; i++)
    {
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);                  // 触发一次转换
        while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);  // 等待完成
        sum += ADC_GetConversionValue(ADC1);                     // 累加结果
    }
    
    return (uint16_t)(sum / 20);  // 返回平均值
}