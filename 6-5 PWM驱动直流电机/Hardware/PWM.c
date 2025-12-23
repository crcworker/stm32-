#include "stm32f10x.h"                  // Device header


void PWM_Init(void)
{
    // 时钟使能
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
//	GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM2,ENABLE);
//	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	
    // GPIO配置
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 定时器基本配置
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period = 100 - 1; // ARR = 99
    TIM_TimeBaseInitStruct.TIM_Prescaler = 36 - 1; // PSC = 719
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
    
    // 假设系统时钟频率为 72 MHz
    // 预分频后的时钟频率 = 72MHz / 720 = 100kHz
    // PWM频率 = 100kHz / 100 = 1kHz
    
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
    
    // PWM通道配置
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0; // 初始占空比50%
	TIM_OC3Init(TIM2, &TIM_OCInitStructure);
//    TIM_OC2Init(TIM2, &TIM_OCInitStructure);
    
    // 启动定时器
    TIM_Cmd(TIM2, ENABLE);
}
/**
 * @brief 设置TIM2定时器通道1的PWM比较值
 * @param Compare: 比较值，范围应在0到TIM2的ARR值之间
 * @return 无
 */
void TIM2_PWM_SetCompare1(uint16_t Compare)
{
    // 可选：添加参数范围检查`
    // if (Compare <= TIM2_GetAutoreload()) {
    TIM_SetCompare1(TIM2, Compare);
    // }
}

void TIM2_PWM_SetCompare2(uint16_t Compare)
{
    // 可选：添加参数范围检查`
    // if (Compare <= TIM2_GetAutoreload()) {
    TIM_SetCompare2(TIM2, Compare);
    // }
}
void TIM2_PWM_SetCompare3(uint16_t Compare)
{
    // 可选：添加参数范围检查`
    // if (Compare <= TIM2_GetAutoreload()) {
    TIM_SetCompare3(TIM2, Compare);
    // }
}