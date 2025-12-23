#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void Key_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

uint8_t Key_GetNum(void) {
    static uint8_t last_key = 0;  // 添加静态变量防重复触发
    uint8_t KeyNum = 0;

    // 检测PB1按键
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0) {  // 正确检测PB1
        Delay_ms(20);
        if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0 && last_key != 1) {
            while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0);  // 正确等待释放
            KeyNum = 1;
            last_key = 1;
        }
    }
    
    // 检测PB11按键
    else if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0) {  // 正确检测PB11
        Delay_ms(20);
        if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0 && last_key != 2) {
            while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0);  // 正确等待释放
            KeyNum = 2;
            last_key = 2;
        }
    } else {
        last_key = 0;  // 无按键时重置状态
    }
    
    return KeyNum;
}
