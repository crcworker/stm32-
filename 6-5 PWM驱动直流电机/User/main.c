#include "stm32f10x.h"              // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "Servo.h"
#include "Motor.h"


uint8_t KeyNum;
int8_t Speed = 0;                   // 电机速度，初始为0
// 标志位：0=正向加速模式（PUSH），1=反向减速模式（PULL）
uint8_t Flag = 0;

/**
 * @brief 在OLED第二行显示当前模式
 */
void OLED_ShowMode(uint8_t currentFlag)
{
    // 清除显示模式的位置，确保新模式覆盖旧模式
    OLED_ShowString(2, 7, "      "); 
    
    if (currentFlag == 0)
    {
        // Flag=0：加速模式，显示 PUSH
        OLED_ShowString(2, 7, "PUSH"); 
    }
    else
    {
        // Flag=1：减速模式，显示 PULL
        OLED_ShowString(2, 7, "PULL"); 
    }
}


int main() {
	
	OLED_Init();
	Motor_Init();
	Key_Init();
	
	Motor_SetSpeed(0);
	
	// OLED 静态显示标签
	OLED_ShowString(1, 1, "Speed:");
    OLED_ShowString(2, 1, "Mode:");
	
	// 初始显示
	OLED_ShowSignedNum(1, 7, Speed, 4);
    OLED_ShowMode(Flag); // 初始显示模式
	
	while(1)
	{
		// 获取按键编号
		KeyNum = Key_GetNum();

		// 按键检测与速度控制逻辑
		if (KeyNum == 1)
		{
			// 定义一个局部变量来跟踪Flag是否发生变化
			uint8_t prevFlag = Flag; 
            
			if (Flag == 0) // 标志位为0：正向加速模式 (0 -> 100)
			{
				Speed += 20;
				
				// 达到或超过最大速度100
				if (Speed >= 100) 
				{
					Speed = 100;     // 钳位在最大速度
					Flag = 1;        // 切换到减速模式
				}
			}
			else // Flag == 1：反向减速模式 (100 -> -100)
			{
				Speed -= 20;
				
				// 达到或低于最小速度-100
				if (Speed <= -100) 
				{
					Speed = -100;    // 钳位在最小速度
					Flag = 0;        // 切换回加速模式
				}
			}
			
			// === 更新显示逻辑 ===
			
			// 1. 速度更新
			Motor_SetSpeed(Speed);
			OLED_ShowSignedNum(1, 7, Speed, 4);
            
            // 2. 模式更新 (如果 Flag 发生变化，则更新 OLED)
            if (Flag != prevFlag)
            {
                OLED_ShowMode(Flag);
            }
		}
		
		Delay_ms(10);
	}
}