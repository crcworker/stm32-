#include "stm32f10x.h" // STM32F1系列器件头文件（寄存器定义、库函数声明）

uint16_t AD_Value[4];

/**
 * @brief 初始化ADC1为多通道单次转换模式 + DMA传输（软件触发）
 *        支持4个通道（PA0~PA3），使用扫描模式 + DMA1_Channel1
 *        适用于需要手动触发一次采集4通道数据的场景
 */
void ADC1_Single_Init(void)
{
    /* ==================== 1. 开启外设时钟 ==================== */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);                       // ADC时钟12MHz

    /* ==================== 2. 配置GPIO为模拟输入模式 ==================== */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0 ;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ==================== 3. 配置ADC常规通道序列 ==================== */
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 4, ADC_SampleTime_55Cycles5);

    /* ==================== 4. 配置ADC基本参数 ==================== */
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_Mode               = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode       = ENABLE;               // 启用扫描（多通道必需）
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;              // 单次转换（手动触发）
    ADC_InitStructure.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign          = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel       = 4;                     // 4个常规通道
    ADC_Init(ADC1, &ADC_InitStructure);

    /* ==================== 5. 配置DMA（ADC → 内存） ==================== */
    DMA_InitTypeDef DMA_InitStructure;
    DMA_StructInit(&DMA_InitStructure);

    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;          // 源：ADC数据寄存器
    DMA_InitStructure.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;   // 源地址固定
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;

    DMA_InitStructure.DMA_MemoryBaseAddr     = (uint32_t)AD_Value;           // 目标：全局数组
    DMA_InitStructure.DMA_MemoryInc          = DMA_MemoryInc_Enable;        // 目标地址递增
    DMA_InitStructure.DMA_MemoryDataSize     = DMA_MemoryDataSize_HalfWord;

    DMA_InitStructure.DMA_BufferSize         = 4;                           // 传输4个数据
    DMA_InitStructure.DMA_Mode               = DMA_Mode_Normal;             // 正常模式（传输完停止）
    DMA_InitStructure.DMA_Priority           = DMA_Priority_Medium;
    DMA_InitStructure.DMA_M2M                = DMA_M2M_Disable;             // 外设到内存

    DMA_Init(DMA1_Channel1, &DMA_InitStructure);

    DMA_Cmd(DMA1_Channel1, ENABLE);
    ADC_DMACmd(ADC1, ENABLE);

    /* ==================== 6. 使能ADC并校准 ==================== */
    ADC_Cmd(ADC1, ENABLE);

    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1));

    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1));
}

/**
 * @brief 初始化ADC1为单通道连续转换模式（软件启动一次后自动连续）
 *        默认使用通道：PA0 (ADC_Channel_0)
 *        适用于需要高频率实时读取最新值的场景
 */
void ADC1_Continuous_Init(void)
{
    /* ==================== 1. 开启外设时钟 ==================== */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    /* ==================== 2. 配置GPIO为模拟输入模式 ==================== */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ==================== 3. 配置ADC常规通道 ==================== */
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);

    /* ==================== 4. 配置ADC基本参数 ==================== */
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_Mode               = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode       = DISABLE;
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
    ADC_InitStructure.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign          = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel       = 1;
    ADC_Init(ADC1, &ADC_InitStructure);

    /* ==================== 5. 使能ADC并校准 ==================== */
    ADC_Cmd(ADC1, ENABLE);

    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1));

    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1));

    /* ==================== 6. 启动连续转换 ==================== */
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

/**
 * @brief 单通道单次转换（软件触发，阻塞等待）
 * @retval ADC转换结果（12位，0~4095）
 */
uint16_t AD_GetValue(void)
{
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
    while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
    return ADC_GetConversionValue(ADC1);
}

/**
 * @brief 单通道20次采样滑动平均值（简单数字滤波）
 * @retval 平均后的ADC值
 */
uint16_t AD_GetAverageValue(void)
{
    uint32_t sum = 0;
    uint8_t i;

    for (i = 0; i < 20; i++)
    {
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);
        while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
        sum += ADC_GetConversionValue(ADC1);
    }

    return (uint16_t)(sum / 20);
}

/**
 * @brief 使用DMA采集4个通道的一次完整数据（手动触发）
 *        调用后AD_Value[0~3]将被更新为最新4通道值
 */
void AD_GetSingleChannelValue(void)
{
    DMA_Cmd(DMA1_Channel1, DISABLE);
    DMA_ClearFlag(DMA1_FLAG_TC1);
    DMA_SetCurrDataCounter(DMA1_Channel1, 4);
    DMA_Cmd(DMA1_Channel1, ENABLE);

    ADC_SoftwareStartConvCmd(ADC1, ENABLE);

    while (DMA_GetFlagStatus(DMA1_FLAG_TC1) == RESET);

    DMA_ClearFlag(DMA1_FLAG_TC1);
}