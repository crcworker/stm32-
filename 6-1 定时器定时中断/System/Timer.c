#include "stm32f10x.h"                  // Device header

extern uint16_t Num; 

void Timer_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    // TIM_InternalClockConfig(TIM2); // 通常可省略

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period = 10000 - 1;
    TIM_TimeBaseInitStruct.TIM_Prescaler = 7200 - 1;
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct); // 这里会置位标志位

    // !!! 关键：在使能中断之前清除标志位 !!!
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    // 或者 TIM_ClearFlag(TIM2, TIM_FLAG_Update);

    // 现在才使能中断源
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    // 配置 NVIC
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); // 最好放在 main 开头全局配置一次

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStructure);

    // 最后启动定时器
    TIM_Cmd(TIM2, ENABLE);
}


void TIM2_IRQHandler(void)
{
	if(TIM_GetFlagStatus(TIM2,TIM_IT_Update) == SET)
	{
		Num ++;
		TIM_ClearFlag(TIM2,TIM_IT_Update);
	}

}