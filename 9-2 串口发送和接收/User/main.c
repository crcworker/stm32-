#include "stm32f10x.h"
#include "Delay.h"
#include "Beep.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "Serial.h"

uint8_t RxData;

int main(void)
{
    OLED_Init();
    OLED_Clear();
    OLED_ShowString(1, 1, "RxData:");
		OLED_ShowString(2, 1, "RxData:");
    Serial_Init();  // 初始化串口（确保波特率9600或115200等常见值）

    while (1)
    {
        /* 检查是否有新数据到达 */
        if (Serial_GetRxFlag() != RESET)
				{
					RxData = Serial_GetRxData();
					OLED_ShowHexNum(1,8,RxData,2);
					char ch = (char)RxData;
					OLED_ShowChar(2, 8, ch);
					Serial_SendByte(RxData);
				}
		}
}
//#include "stm32f10x.h"  // Device header
//#include "Delay.h"
//#include "Beep.h"
//#include "LED.h"
//#include "Key.h"
//#include "OLED.h"
//#include "Serial.h"     // 确保你的串口头文件包含 Serial_Init 和相关函数

//int main(void)
//{
//    /* 初始化OLED */
//    OLED_Init();

//    /* 清屏 */
//    OLED_Clear();

//    /* 初始化串口（USART1） */
//    Serial_Init();  // 或 USART1_Init()

//    /* 可选：在OLED上显示提示信息 */
//    OLED_ShowString(1, 1, "Waiting data...");

//    while (1)
//    {
//        /* 检查接收标志位 RXNE (Receive Data Register Not Empty) */
//        if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != RESET)
//        {
//            /* 读取接收到的字节（读取后标志位自动清除） */
//            uint8_t received_data = (uint8_t)USART_ReceiveData(USART1);

//            /* 示例：在OLED上显示接收到的字符（ASCII） */
//            OLED_ShowChar(2, 1, received_data);          // 显示单个字符
//            // OLED_ShowString(2, 1, "Recv: ");           // 可加提示文字
//            // OLED_ShowNum(2, 7, received_data, 3);      // 或显示十进制数值

//            /* 示例：回显到电脑（让串口助手看到） */
//            Serial_SendByte(received_data);              // 回显
//            Serial_SendString("\r\n");                   // 换行
//        }

//        /* 可加小延时，降低CPU占用（可选，非必须） */
//         Delay_ms(10);
//    }
//}