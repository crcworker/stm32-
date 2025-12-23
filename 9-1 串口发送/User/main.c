#include "stm32f10x.h"  // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "Serial.h"

int main(void)
{
    /* 初始化OLED */
    OLED_Init();

    /* 清屏 */
    OLED_Clear();
	
		uint32_t num = 12345;
    float temp = 36.68;
    uint16_t adc[4] = {1024, 2048, 3072, 4095};
		
		Serial_Init();
		Serial_SendByte(0x41);
		uint8_t  data8[6]  = {0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x0A};
		Serial_SendArray(data8,6);
		Serial_SendNumber(4294967295UL, 0);  // 显示：4294967295（最大32位数）
		Serial_SendString("HelloWorld\r\n");
		
		printf("Hello World\r\n");
		printf("ADC Value: %d\r\n", 2311);
		printf("Temperature = %.2f C\r\n", 123.2);
		
		
    while (1)
    {
				Serial_Printf("Number: %lu\r\n", num);                    // 无符号长整型
        Serial_Printf("Temperature: %.2f C\r\n", temp);          // 浮点数（2位小数）
        Serial_Printf("ADC0=%d, ADC1=%d, ADC2=%d, ADC3=%d\r\n", 
                      adc[0], adc[1], adc[2], adc[3]);           // 多参数
        
        Serial_Printf("Hex: 0x%08lX, Binary: %lb\r\n", num, num); // 十六进制和二进制（%b需自行实现或省略）

        Delay_ms(2000);
    }
}