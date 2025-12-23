#include "stm32f10x.h"              // Device header
#include "OLED.h"                   // 假设你把OLED的头文件也放进来了
#include "pwm.h"                    // 假设你把 PWM 初始化和设置函数放到了 pwm.h/pwm.c 中
#include "IC.h" 

int main() {
	
	OLED_Init();
	PWM_Init();
	TIM3_PWMInput_Init();
	
	TIM2_PWM_SetCompare1(50);
	PWM_SetPrescaler(720-1);
	
	OLED_ShowString(1, 1, "Freq:00000Hz");
	OLED_ShowString(2, 1, "Duty:00%");
   while(1)
	{
		OLED_ShowNum(1,6,TIM3_GetFrequency(),5);
		OLED_ShowNum(2,6,TIM3_GetDuty(),2);
	}
}