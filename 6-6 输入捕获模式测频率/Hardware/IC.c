#include "stm32f10x.h"

/* ==================== 全局变量（主循环随时读取） ==================== */
volatile uint32_t PWM_Frequency      = 0;    // 当前测得的 PWM 频率（单位：Hz）
volatile uint32_t PWM_DutyPermille   = 0;    // 当前占空比（千分比：0~1000 → 0.0%~100.0%）
volatile uint32_t PWM_PeriodCount    = 0;    // 当前周期的计数值（调试用，可删）
volatile uint32_t PWM_PulseCount     = 0;    // 当前高电平计数值（调试用，可删）

// 定时器计数频率 = 1MHz → 每1μs计数一次，方便计算
#define TIMER_CLK_HZ    1000000UL

/**
  * @brief  TIM3_CH1（PA6）PWM 输入模式初始化（官方推荐方式）
  *         使用 TI1FP1 边沿触发 + 从模式复位计数器
  *         特点：零中断、实时性极高、代码最简、精度最高
  *         适用于测量舵机、ESC、电机驱动、RC接收机等 PWM 信号
  */
void TIM3_PWMInput_Init(void)
{
    /* ------------------- 1. 使能外设时钟 ------------------- */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);   // 使能 TIM3 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);  // 使能 GPIOA 时钟

    /* ------------------- 2. PA6 配置为上拉输入 ------------------- */
    // 输入捕获必须是输入模式，上拉可防止悬空抖动
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_6;            // PA6 → TIM3_CH1
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;         // 上拉输入（推荐）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ------------------- 3. TIM3 基础配置：1MHz 计数频率 ------------------- */
    // 72MHz / (71+1) = 1MHz → 计数周期 1μs，方便计算时间
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure = {0};
    TIM_TimeBaseStructure.TIM_Period        = 0xFFFF;      // 计数器最大值（16位）
    TIM_TimeBaseStructure.TIM_Prescaler     = 72 - 1;      // 预分频器：72分频 → 1MHz
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; // 不分频（用于滤波和死区）
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;  // 向上计数
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    /* ------------------- 4. 配置 PWM 输入模式（最关键一步！） ------------------- */
    // PWMI 模式：一个通道同时测频率 + 占空比
    // CCR1 = 高电平计数值，CCR2 = 周期计数值（我们用 CNT + Reset 模式替代 CCR2）
    TIM_ICInitTypeDef TIM_ICInitStructure = {0};
    TIM_ICInitStructure.TIM_Channel     = TIM_Channel_1;            // 使用通道1
    TIM_ICInitStructure.TIM_ICPolarity  = TIM_ICPolarity_Rising;    // 上升沿开始计数（实际不影响）
    TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; // 直接使用 TI1
    TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;           // 不预分频
    TIM_ICInitStructure.TIM_ICFilter    = 0x03;                     // 轻微数字滤波，防抖动（0x00~0x0F）
    TIM_ICInit(TIM3, &TIM_ICInitStructure);                     // IC初始化

    /* ------------------- 5. 配置触发源和从模式（核心！） ------------------- */
    // 每当 TI1FP1 出现有效边沿（上升或下降），立即复位 CNT 计数器
    TIM_SelectInputTrigger(TIM3, TIM_TS_TI1FP1);   // 触发源 = TI1FP1（经过滤波的通道1）
    TIM_SelectSlaveMode(TIM3, TIM_SlaveMode_Reset); // 触发时复位计数器 → 永远从0开始计数

    /* ------------------- 6. 使能捕获通道并启动定时器 ------------------- */
    TIM_Cmd(TIM3, ENABLE);                             // 启动定时器，开始工作
}

/**
  * @brief  获取当前 PWM 频率（使用 TIM_GetCapture1，官方最推荐方式）
  * @param  无
  * @retval 当前频率（单位：Hz），无信号或无效时返回 0
  */
uint32_t TIM3_GetFrequency(void)
{
    uint32_t period = TIM_GetCapture1(TIM3);   // CCR1 在 PWMI + Reset 模式下保存的就是完整周期计数值

    if (period > 0 && period < 0xFFFF)         // 过滤无效值（0=无信号，0xFFFF=未初始化）
    {
        return TIMER_CLK_HZ / (period+1);          // 直接返回计算好的频率（Hz）
    }

    return 0;  // 无有效信号时返回 0
}


