#include "stm32f10x.h"
#include "Delay.h"  // 必须确保延时函数正确实现

void Buzzer_Init(void) {
    // 1. 使能GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // 2. 配置PB12为推挽输出
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 3. 初始状态关闭蜂鸣器
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
    
    // 4. 硬件自检（可选）
    GPIO_ResetBits(GPIOB, GPIO_Pin_12);
    Delay_ms(50);
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

void Buzzer_ON(void) {
    GPIO_ResetBits(GPIOB, GPIO_Pin_12);  // 低电平触发
}

void Buzzer_OFF(void) {
    GPIO_SetBits(GPIOB, GPIO_Pin_12);    // 高电平关闭
}

void Buzzer_Toggle(void) {
    GPIOB->ODR ^= GPIO_Pin_12;           // 状态翻转
}

void Buzzer_Beep(uint16_t duration_ms) {
    Buzzer_ON();
    Delay_ms(duration_ms);  // 需要精确延时时需关闭中断
    Buzzer_OFF();
}