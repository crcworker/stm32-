#include "stm32f10x.h"                 // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h" 
#include "Key.h"
#include "OLED.h"



int main() {
	

	OLED_Init();
    // 清屏（假设你的清屏函数是 OLED_Clear()）
    OLED_Clear();

    // 延时一段时间，以便观察清屏效果
    // Delay_ms(500); // 请根据你的延时函数进行替换

    // --- 测试 OLED_ShowChar ---
    OLED_ShowChar(1, 1, '0');      // 在第0行第0列显示字符 'A'

    while(1)
	{
		
	}
}  

