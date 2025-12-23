#include "stm32f10x.h"                  // 设备外设寄存器定义
#include "Delay.h"                      // 延时函数
#include "OLED.h"                       // OLED显示屏驱动
#include "Serial.h"                     // 串口通信驱动
#include "Key.h"   
#include "LED.h"

uint8_t KeyNum;                         // 补全：定义按键键值变量

int main(void)
{
    /* 1. 硬件初始化 */
    OLED_Init();                        // 初始化OLED
    Serial_Init();                      // 初始化串口
    Key_Init();                         // 补全：初始化按键
    LED_Init();                         // 补全：初始化LED（可选）
    
    /* 2. 静态文字显示 */
    OLED_Clear();
    OLED_ShowString(1, 1, "TxPacket:"); // 第一行：标题
    OLED_ShowString(3, 1, "RxPacket:"); // 第三行：标题
    
    /* 3. 初始化发送数据包内容 */
    Serial_TxPacket[0] = 0x11;
    Serial_TxPacket[1] = 0x22;
    Serial_TxPacket[2] = 0x33;
    Serial_TxPacket[3] = 0x44;

    while (1)
    {
        // 获取按键键值
        KeyNum = Key_GetNum();
        
        // 补全：if 语句必须加括号 ()
        if (KeyNum == 1)
        {
            // 数据自增，模拟数据变化
            Serial_TxPacket[0]++;
            Serial_TxPacket[1]++;
            Serial_TxPacket[2]++;
            Serial_TxPacket[3]++;
            
            // 执行发送数据包 [FF, D0, D1, D2, D3, FE]
            Serial_SendPacket(); 
            
            // 补全：在第2行显示“发送”的数据 (Tx)
            OLED_ShowHexNum(2, 1,  Serial_TxPacket[0], 2);
            OLED_ShowHexNum(2, 4,  Serial_TxPacket[1], 2);
            OLED_ShowHexNum(2, 7,  Serial_TxPacket[2], 2);
            OLED_ShowHexNum(2, 10, Serial_TxPacket[3], 2);
        }

        /* 4. 检查是否接收到完整数据包 */
        if (Serial_GetRxFlag() == 1) 
        {
            // 补全：在第4行显示“接收”的数据 (Rx)
            // 修正了列坐标偏移，使其排列整齐
            OLED_ShowHexNum(4, 1,  Serial_RxPacket[0], 2);
            OLED_ShowHexNum(4, 4,  Serial_RxPacket[1], 2);
            OLED_ShowHexNum(4, 7,  Serial_RxPacket[2], 2);
            OLED_ShowHexNum(4, 10, Serial_RxPacket[3], 2);
            
            // 接收成功时，翻转一次LED作为反馈（可选）
             LED1_Turn(); 
        }
    }
}