#include "stm32f10x.h"
// 定时器计数频率 = 1MHz → 每1μs计数一次，方便计算
#define TIMER_CLK_HZ 1000000UL

/**
  * @brief TIM3_CH1（PA6）PWM 输入模式初始化（官方推荐方式）
  * 使用 TI1FP1 边沿触发 + 从模式复位计数器
  * 特点：零中断、实时性极高、代码最简、精度最高
  * 适用于测量舵机、ESC、电机驱动、RC接收机等 PWM 信号
  */
void TIM3_PWMInput_Init(void)
{
    /* ------------------- 1. 使能外设时钟 ------------------- */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); // 使能 TIM3 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); // 使能 GPIOA 时钟

    /* ------------------- 2. PA6 配置为上拉输入 ------------------- */
    // 输入捕获必须是输入模式，上拉可防止悬空抖动
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_6;     // PA6 → TIM3_CH1
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;  // 上拉输入（推荐）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ------------------- 3. TIM3 基础配置：1MHz 计数频率 ------------------- */
    // 72MHz / (71+1) = 1MHz → 计数周期 1μs，方便计算时间
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure = {0};
    TIM_TimeBaseStructure.TIM_Period        = 0xFFFF;                  // 计数器最大值（16位）
    TIM_TimeBaseStructure.TIM_Prescaler     = 72 - 1;                  // 预分频器：72分频 → 1MHz
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;            // 不分频
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;      // 向上计数
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    /* ------------------- 4. 配置 PWM 输入模式（最关键一步！） ------------------- */
    // 注意：这里使用 TIM_ICPolarity_Rising + TIM_PWMIConfig
    // → CH1 捕获上升沿 → CCR1 = 完整周期
    // → CH2 自动被配置为下降沿 → CCR2 = 高电平时间
    TIM_ICInitTypeDef TIM_ICInitStructure = {0};
    TIM_ICInitStructure.TIM_Channel     = TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICPolarity  = TIM_ICPolarity_Rising;   // 主通道捕获上升沿
    TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitStructure.TIM_ICFilter    = 0x03;                    // 轻微滤波防抖
    TIM_PWMIConfig(TIM3, &TIM_ICInitStructure);                    // 自动配置 CH1+CH2

    /* ------------------- 5. 配置触发源和从模式（核心！） ------------------- */
    // 上升沿（TI1FP1）触发计数器复位 → CNT 永远从 0 开始计数，更稳定
    TIM_SelectInputTrigger(TIM3, TIM_TS_TI1FP1);   // 触发源 = 经过滤波的通道1
    TIM_SelectSlaveMode(TIM3, TIM_SlaveMode_Reset); // 上升沿到来时立即复位 CNT

    /* ------------------- 6. 使能捕获通道并启动定时器 ------------------- */
    TIM_Cmd(TIM3, ENABLE); // 启动定时器，开始工作
}

/**
  * @brief 获取当前 PWM 频率（单位：Hz）
  * @note  当前配置下 CCR1 保存的是完整周期（因为上升沿触发复位 + 捕获）
  */
uint32_t TIM3_GetFrequency(void)
{
    uint32_t period = TIM_GetCapture1(TIM3); // CCR1 = 完整一个周期的计数值（μs）
    if (period > 0 && period < 0xFFFF)
    {
        return TIMER_CLK_HZ / (period + 1);   // +1 是因为计数是从0开始的（包含起点）
    }
    return 0; // 无信号返回 0
}

/* 占空比：万分比（0~10000），当前配置下必须是 CCR2 ÷ CCR1 */
/* 原因：CCR1=周期，CCR2=高电平时间 */
uint32_t TIM3_GetDuty(void)
{
    // 你原来的计算逻辑基本正确，加个+1是为了和频率那里保持一致（可要可不要）
    // 如果你想更精确，可以直接去掉 +1，用下面这行（推荐）：
    // return (TIM_GetCapture2(TIM3) * 10000UL) / TIM_GetCapture1(TIM3);
    return (TIM_GetCapture2(TIM3) + 1) * 100 / TIM_GetCapture1(TIM3);
    //                        ↑ 高电平         ↑ 周期
}