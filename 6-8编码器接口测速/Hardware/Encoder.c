#include "stm32f10x.h" // 包含STM32F10x系列标准外设库头文件，提供寄存器和库函数的定义


void EncoderInit(void)
{
    /* ------------------- 1. 使能外设时钟 ------------------- */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);    // 使能 TIM3 定时器时钟（TIM3 挂在 APB1 总线上）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  // 使能 GPIOA 时钟（TIM3_CH1 和 TIM3_CH2 默认映射到 PA6 和 PA7）

    /* ------------------- 2. PA6 和 PA7 配置为上拉输入 ------------------- */
    // 编码器输入通道必须是输入模式，上拉电阻可防止引脚悬空时的信号抖动。
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7;         // PA6 (TIM3_CH1, A相) 和 PA7 (TIM3_CH2, B相)
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;           // 上拉输入（通常推荐使用浮空输入或上拉输入）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ------------------- 3. TIM3 基础配置：1MHz 计数频率 ------------------- */
    // 【注意：此处的预分频值与注释冲突，实际计数频率为 72MHz】
    // 预期：72MHz / (71+1) = 1MHz → 计数周期 1μs，方便计算时间
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure = {0};
    TIM_TimeBaseStructure.TIM_Period        = 0xFFFF;      // 计数器最大值（16位，用于设置计数范围）
    TIM_TimeBaseStructure.TIM_Prescaler     = 1 - 1;       // 实际预分频值为 0，计数时钟 = 72MHz / (0+1) = 72MHz
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; // 时钟不分频，不影响计数
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;  // 向上计数模式
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    /* ------------------- 4. 配置编码器输入模式 ------------------- */
    
    // 【冗余配置警告：以下两个 TIM_ICInit 配置将被随后的 TIM_EncoderInterfaceConfig 覆盖】
    
    TIM_ICInitTypeDef TIM_ICInitStructure = {0};
    TIM_ICStructInit(&TIM_ICInitStructure); // 使用默认值初始化结构体
    
    TIM_ICInitStructure.TIM_Channel     = TIM_Channel_1;          // 配置通道 1 (PA6)
    TIM_ICInitStructure.TIM_ICFilter    = 0x03;                   // 轻微数字滤波，消除抖动
    TIM_ICInit(TIM3, &TIM_ICInitStructure);                     // 写入 TIM3 通道 1 的配置
    
    TIM_ICInitStructure.TIM_Channel     = TIM_Channel_2;          // 配置通道 2 (PA7)
    TIM_ICInitStructure.TIM_ICFilter    = 0x03;                   // 轻微数字滤波，消除抖动
    TIM_ICInit(TIM3, &TIM_ICInitStructure);                     // 写入 TIM3 通道 2 的配置
    
    // 编码器接口核心配置：覆盖前面的 TIM_ICInit 调用，正式启用编码器模式。
    // TIM_EncoderMode_TI12：使用 TI1 和 TI2 两个输入，实现四倍频计数（最高精度）
    // 两个 TIM_ICPolarity_Rising：表示 TI1FP1 和 TI2FP2 信号都配置为不反相
    TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Falling,TIM_ICPolarity_Falling);

    TIM_Cmd(TIM3,ENABLE); // 启动 TIM3 定时器，开始编码器计数
}

/**
 * @brief  获取当前编码器计数值
 * @param  无
 * @retval 当前计数器值（即编码器脉冲数）
 */
int16_t Encoder_Get(void)
{
    int16_t temp;
	  temp = TIM_GetCounter(TIM3);
		TIM_SetCounter(TIM3,0);
    return temp;
}