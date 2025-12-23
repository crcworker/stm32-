#include "stm32f10x.h"
#include "Delay.h"
#include "OLED.h"
#include "MPU6050.h"

int16_t AX, AY, AZ, GX, GY, GZ;

int main() {
    OLED_Init();
    MPU6050_Init();
    
    // 静态标签显示
    OLED_ShowString(1, 1, "A:"); // 左侧加速度
    OLED_ShowString(1, 9, "G:"); // 右侧角速度
    
    while(1)
    {
        int32_t SumAX = 0, SumAY = 0, SumAZ = 0;
        int32_t SumGX = 0, SumGY = 0, SumGZ = 0;
        
        // 采样 10 次取平均
        for (uint8_t i = 0; i < 10; i++)
        {
            MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
            SumAX += AX; SumAY += AY; SumAZ += AZ;
            SumGX += GX; SumGY += GY; SumGZ += GZ;
            Delay_ms(10);
        }

        // --- 物理量换算并放大100倍 ---
        // 加速度 (单位: 0.01g)
        int16_t resAX = (int16_t)(SumAX * 100 / 10 / 2048);
        int16_t resAY = (int16_t)(SumAY * 100 / 10 / 2048);
        int16_t resAZ = (int16_t)(SumAZ * 100 / 10 / 2048);
        
        // 角速度 (单位: 0.01 deg/s)
        int16_t resGX = (int16_t)(SumGX * 100 / 10 / 16.4f);
        int16_t resGY = (int16_t)(SumGY * 100 / 10 / 16.4f);
        int16_t resGZ = (int16_t)(SumGZ * 100 / 10 / 16.4f);

        // --- OLED 显示布局 ---
        // 左侧第一列 (1-8列): 加速度 X, Y, Z (单位 0.01g)
        OLED_ShowSignedNum(1, 3, resAX, 4); 
        OLED_ShowSignedNum(2, 3, resAY, 4);
        OLED_ShowSignedNum(3, 3, resAZ, 4);

        // 右侧第五列/第九位 (9-16列): 角速度 X, Y, Z (单位 0.01 deg/s)
        OLED_ShowSignedNum(1, 11, resGX, 5);
        OLED_ShowSignedNum(2, 11, resGY, 5);
        OLED_ShowSignedNum(3, 11, resGZ, 5);
        
        // 第四行显示设备ID，确保通信正常
        OLED_ShowString(4, 1, "ID:");
        OLED_ShowHexNum(4, 4, MPU6050_GetID(), 2);
    }
}



//uint8_t MyDevices[10]; // 存储发现的设备地址
//uint8_t DeviceCount = 0;

//int main(void)
//{
//    OLED_Init();
//    MyI2C_Init();
//    
//    OLED_ShowString(1, 1, "I2C Scanning...");
//    
//    // 调用封装好的扫描函数
//    DeviceCount = MyI2C_Scan(MyDevices, 10);
//    
//    OLED_Clear();
//    OLED_ShowString(1, 1, "Found Count:");
//    OLED_ShowNum(1, 13, DeviceCount, 1);
//    
//    if (DeviceCount == 0)
//    {
//        OLED_ShowString(2, 1, "No Device!");
//    }
//    
//    while(1)
//    {
//        for (uint8_t i = 0; i < DeviceCount; i++)
//        {
//            OLED_ShowString(2, 1, "Addr: 0x");
//            OLED_ShowHexNum(2, 9, MyDevices[i], 2);
//            Delay_ms(1000); // 每一秒轮播一个地址
//        }
//    }
//}

//int main() {
//    uint8_t addr;
//    uint8_t count = 0;
//    uint8_t FoundAddresses[10]; // 假设最多发现10个设备
//    
//    OLED_Init();
//    MyI2C_Init();
//    
//    OLED_ShowString(1, 1, "Scanning...");

//    for (addr = 0x01; addr <= 0x7F; addr++) 
//    {
//        uint8_t sendByte = addr << 1; // 将7位地址转为8位写格式
//        
//        MyI2C_Start();
//        MyI2C_SendByte(sendByte);
//        uint8_t Ack = MyI2C_ReceiveAck();
//        MyI2C_Stop();

//        // 实时显示当前正在扫描的地址 (第1行1列)
//        OLED_ShowHexNum(2, 1, sendByte, 2);
//        
//        if (Ack == 0) // 发现设备响应
//        {
//            if (count < 10) 
//            {
//                FoundAddresses[count] = sendByte;
//                count++;
//            }
//        }
//        Delay_ms(10); // 稍微停顿，保证扫描稳定性
//    }

//    // 扫描完成后的展示
//    OLED_Clear();
//    OLED_ShowString(1, 1, "Done! Found:");
//    OLED_ShowNum(1, 13, count, 1); // 显示找到的设备数量

//    if (count == 0) {
//        OLED_ShowString(2, 1, "No Device!");
//    } else {
//        while(1) 
//        {
//            for (uint8_t i = 0; i < count; i++) 
//            {
//                // 循环显示找到的地址
//                OLED_ShowString(2, 1, "Addr: ");
//                OLED_ShowHexNum(2, 7, FoundAddresses[i], 2);
//                Delay_ms(1000); // 每个地址显示 1 秒
//            }
//        }
//    }
//}