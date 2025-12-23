#include "stm32f10x.h"      // STM32F1系列器件头文件（寄存器定义、库函数声明）

/**
 * @brief  初始化ADC1为单通道单次转换模式（软件触发）
 *         默认使用通道：PA0 (ADC_Channel_0)
 *         适用于偶尔采样、精确控制每次转换的场景
 */
void ADC1_Single_Init(void)
{
    /* ==================== 1. 开启外设时钟 ==================== */
    // 开启GPIOA和ADC1的时钟（APB2总线）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    
    // 配置ADC专用时钟：PCLK2 (72MHz) 分频6 → 12MHz
    // STM32F1要求ADC时钟 ≤ 14MHz，12MHz是推荐值，可获得最佳精度
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    /* ==================== 2. 配置GPIO为模拟输入模式 ==================== */
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 只配置PA0为模拟输入（AIN模式关闭数字缓冲器，减少干扰和功耗）
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;          // PA0 → ADC_IN0
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AIN;       // 模拟输入模式（必须）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;    // 模拟模式下速度设置无效，可任意填
    
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ==================== 3. 配置ADC常规通道 ==================== */
    // 配置通道0为序列第1位（Rank=1），采样时间55.5周期
    // 采样时间越长精度越高，但转换速度越慢，可根据需求调整
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);

    /* ==================== 4. 配置ADC基本参数 ==================== */
    ADC_InitTypeDef ADC_InitStructure;
    
    ADC_InitStructure.ADC_Mode               = ADC_Mode_Independent;         // 独立模式
    ADC_InitStructure.ADC_ScanConvMode       = DISABLE;                     // 单通道，不启用扫描
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;                     // 单次转换（每次软件触发一次）
    ADC_InitStructure.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;   // 软件触发
    ADC_InitStructure.ADC_DataAlign          = ADC_DataAlign_Right;         // 数据右对齐（12位在低位）
    ADC_InitStructure.ADC_NbrOfChannel       = 1;                           // 仅1个常规通道
    
    ADC_Init(ADC1, &ADC_InitStructure);

    /* ==================== 5. 使能ADC ==================== */
    ADC_Cmd(ADC1, ENABLE);

    /* ==================== 6. ADC校准（推荐上电后执行） ==================== */
    // 先复位校准寄存器
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));  // 等待复位完成
    
    // 再启动正式校准，硬件自动计算偏移并保存
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));       // 等待校准完成
}

/**
 * @brief  初始化ADC1为单通道连续转换模式（软件启动一次后自动连续）
 *         默认使用通道：PA0 (ADC_Channel_0)
 *         适用于需要高频率实时读取最新值的场景
 */
void ADC1_Continuous_Init(void)
{
    /* ==================== 1. 开启外设时钟 ==================== */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);  // 12MHz

    /* ==================== 2. 配置GPIO为模拟输入模式 ==================== */
    GPIO_InitTypeDef GPIO_InitStructure;
    
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0;      // PA0 → ADC_IN0
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ==================== 3. 配置ADC常规通道 ==================== */
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);

    /* ==================== 4. 配置ADC基本参数 ==================== */
    ADC_InitTypeDef ADC_InitStructure;
    
    ADC_InitStructure.ADC_Mode               = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode       = DISABLE;                     // 单通道
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;                     // 关键：开启连续转换
    ADC_InitStructure.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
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

    /* ==================== 7. 软件启动第一次转换（之后自动连续） ==================== */
    // 只需触发一次，后续ADC会自动反复转换
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

/**
 * @brief  获取单次ADC转换值（软件触发，阻塞等待）
 * @retval ADC转换结果（12位，0~4095）
 * @note   适用于单次模式（ADC1_Single_Init 初始化后使用）
 */
uint16_t AD_GetValue(void)
{
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);                  // 软件触发一次转换
    
    while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);   // 等待转换结束（EOC置位）
    
    return ADC_GetConversionValue(ADC1);                     // 读取结果（读取后EOC自动清零）
}

/**
 * @brief  获取20次采样的滑动平均值（简单数字滤波，抑制噪声跳变）
 * @retval 平均后的ADC值
 * @note   每次调用会进行20次完整转换并取平均，适合显示稳定值
 */
uint16_t AD_GetAverageValue(void)
{
    uint32_t sum = 0;
    uint8_t i;
    
    for(i = 0; i < 20; i++)
    {
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);              // 触发一次转换
        while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET); // 等待完成
        sum += ADC_GetConversionValue(ADC1);                  // 累加
    }
    
    return (uint16_t)(sum / 20);  // 返回平均值
}

/**
 * @brief  对指定通道进行一次单次转换并返回结果（手动切换通道）
 * @param  channel: ADC_Channel_0 ~ ADC_Channel_3（对应PA0~PA3）
 * @retval 转换结果 (0~4095)
 * @note   必须在非扫描模式（NbrOfChannel=1）下使用
 */
uint16_t AD_GetSingleChannelValue(uint8_t channel)
{
    // 动态配置当前通道（Rank固定为1）
    ADC_RegularChannelConfig(ADC1, channel, 1, ADC_SampleTime_55Cycles5);
    
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);                  // 触发转换
    
    while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);   // 等待完成
    
    return ADC_GetConversionValue(ADC1);                     // 返回结果
}

/**
 * @brief  依次采样PA0~PA3四个通道的值（手动切换通道方式）
 * @param  buffer: 指向长度至少为4的uint16_t数组，用于存储结果
 * @note   适用于STM32F1系列，避免扫描模式下数据覆盖问题
 */
void AD_GetMultiChannelValue(uint16_t *buffer)
{
    buffer[0] = AD_GetSingleChannelValue(ADC_Channel_0);  // PA0
    buffer[1] = AD_GetSingleChannelValue(ADC_Channel_1);  // PA1
    buffer[2] = AD_GetSingleChannelValue(ADC_Channel_2);  // PA2
    buffer[3] = AD_GetSingleChannelValue(ADC_Channel_3);  // PA3
}