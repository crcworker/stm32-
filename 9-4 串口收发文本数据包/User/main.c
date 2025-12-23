#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "Key.h"   
#include "LED.h"
#include "string.h" // 必须包含，用于 strcmp

uint8_t KeyNum;

int main(void)
{
    /* 1. 硬件初始化 */
    OLED_Init();
    Serial_Init();
    Key_Init();
    LED_Init();
    
    /* 2. 静态文字显示 */
    OLED_Clear();
    OLED_ShowString(1, 1, "Last Cmd:"); // 第一行改为显示指令状态
    OLED_ShowString(3, 1, "Rx Data:");  // 第三行显示原始接收字符

    while (1)
    {
        /* 检查串口是否接收到以 @ 开头 \r\n 结尾的数据包 */
        if (Serial_GetRxFlag() == 1)
        {
            // 清除第4行（显示原始数据）和第2行（显示判断结果）
            OLED_ShowString(2, 1, "                "); 
            OLED_ShowString(4, 1, "                ");
            
            // 在第4行实时显示收到的内容
            OLED_ShowString(4, 1, Serial_RxPacket);

            /* 3. 使用 string.h 的 strcmp 进行逻辑判断 */
            if (strcmp(Serial_RxPacket, "on") == 0)
            {
                LED1_ON();
                OLED_ShowString(2, 1, "Status: ON ");
                Serial_Printf("Received: ON, LED1 is now ON\r\n");
            }
            else if (strcmp(Serial_RxPacket, "off") == 0)
            {
                LED1_OFF();
                OLED_ShowString(2, 1, "Status: OFF");
                Serial_Printf("Received: OFF, LED1 is now OFF\r\n");
            }
            else
            {
                // 如果接收到的不是上面两个字符串
                OLED_ShowString(2, 1, "Status: ERROR");
                Serial_Printf("Command Error: [%s]\r\n", Serial_RxPacket);
            }
        }
    }
}