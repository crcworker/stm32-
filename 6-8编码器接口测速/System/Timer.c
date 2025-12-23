#include "stm32f10x.h"      // 包含 STM32F10x 基础定义和库函数
#include "Encoder.h"        // 包含编码器函数声明，用于调用 Encoder_Get()

// 外部声明一个全局变量 Speed，用于存储定时器中断周期内采集到的编码器值
extern int16_t Speed;

/**
 * @brief  定时器 2 初始化函数
 * 配置 TIM2 为周期性定时器，用于定时触发中断来读取编码器计数值。
 * * * 目标：生成 1.0 秒的中断周期。
 * * TIM2 时钟源 f_TIMCLK = 72MHz (APB1 时钟 x 2)
 * 周期计算公式：T = (PSC + 1) * (ARR + 1) / f_TIMCLK
 * * **最终配置 (1.0s 周期)：**
 * PSC + 1 = 7200
 * ARR + 1 = 10000
 * T = (7200 * 10000) / 72,000,000 Hz = 1.0s 
 */
void Timer_Init(void)
{
    /* ------------------- 1. 使能外设时钟 ------------------- */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); // 使能 TIM2 定时器时钟

    /* ------------------- 2. 定时器基础配置 ------------------- */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;     // 时钟不分频
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数模式
    
    // **ARR**：9999。实际计数值 10000。
    // -------------------------------------------------------------
    TIM_TimeBaseInitStruct.TIM_Period = 10000 - 1;              // <-- 已修改为 9999
    // -------------------------------------------------------------
    
    // **PSC**：7199。实际分频系数 7200。
    TIM_TimeBaseInitStruct.TIM_Prescaler = 7200 - 1;            
    
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;           
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);            

    /* ------------------- 3. 中断配置 ------------------- */
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    /* ------------------- 4. NVIC (中断控制器) 配置 ------------------- */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;                       
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;                       
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;             
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;                    
    NVIC_Init(&NVIC_InitStructure);

    /* ------------------- 5. 启动定时器 ------------------- */
    TIM_Cmd(TIM2, ENABLE); 
}

/**
 * @brief  TIM2 中断服务函数
 * 在定时器更新中断发生时被调用，用于定时采集编码器速度。
 */
void TIM2_IRQHandler(void)
{
	if(TIM_GetFlagStatus(TIM2, TIM_IT_Update) == SET)
	{
		// 在这里调用，Speed 将自动获取增量值，且 TIM3 自动被清零
		Speed = Encoder_Get(); 
		TIM_ClearFlag(TIM2, TIM_IT_Update);
	}
}