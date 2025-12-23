#include "stm32f10x.h"                 // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h" 
#include "Key.h"
#include "OLED.h"
#include "Timer.h"

uint16_t Num;


int main() {
	

	OLED_Init();
    // 清屏（假设你的清屏函数是 OLED_Clear()）
	Timer_Init();
    // 延时一段时间，以便观察清屏效果
    

    // --- 测试 OLED_ShowChar ---
    OLED_ShowString(1, 1, "Num:");    

    while(1)
	{
		OLED_ShowNum( 1, 5, Num ,5);
		OLED_ShowNum( 2, 5, Timer_GetCounter() ,5);
	}
}  

void TIM2_IRQHandler(void)
{
	if(TIM_GetFlagStatus(TIM2,TIM_IT_Update) == SET)
	{
		Num ++;
		TIM_ClearFlag(TIM2,TIM_IT_Update);
	}

}