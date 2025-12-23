#include "stm32f10x.h"                  // Device header
#include "Delay.h" 

// LightSensor.h 添加宏定义
#define LIGHT_SAMPLE_COUNT 5  // 采样次数
#define LIGHT_THRESHOLD    3  // 触发阈值


void LightSensor_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
		
}


// LightSensor.c 修改获取函数
uint8_t LightSensor_Get(void) {
    uint8_t count = 0;
    for(uint8_t i = 0; i < LIGHT_SAMPLE_COUNT; i++) {
        if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0) { // 光照时低电平
            count++;
        }
        Delay_ms(2);  // 采样间隔
    }
    return (count >= LIGHT_THRESHOLD) ? 1 : 0;  // 超过阈值判定为光照
}
