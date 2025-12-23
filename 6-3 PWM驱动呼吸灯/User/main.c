#include "stm32f10x.h"                 // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h" 
#include "Key.h"
#include "OLED.h"
#include "PWM.h"



int main() {
	
    uint16_t i;
	OLED_Init();
	PWM_Init();

	
    while(1)
	{
//		for (i=0; i<=999; i++) // 最大值改为99而不是100
//		{
//			TIM2_PWM_SetCompare1(i);
//			Delay_ms(10);
//		}
//		for (i=0; i<=999; i++) // 最大值改为99而不是100
//		{
//			TIM2_PWM_SetCompare1(999-i);
//			Delay_ms(10);
//		}
	}
}  

