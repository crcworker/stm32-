#include "stm32f10x.h"      // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h"
#include "MyDMA.h"          // 包含我们之前写的 DMA 头文件

// 源数据（要拷贝的内容）
uint8_t DataA[] = {0x01, 0x02, 0x03, 0x04};

// 目标缓冲区（初始为 0）
uint8_t DataB[] = {0, 0, 0, 0};

int main(void)
{
    // 初始化外设
    OLED_Init();

    // 第 1 行：标题
    OLED_ShowString(1, 1, "DMA Mem2Mem Test");

    // 第 2 行：显示源数据 DataA
    OLED_ShowString(2, 1, "A:");
    OLED_ShowHexNum(2, 4,  DataA[0], 2);
    OLED_ShowHexNum(2, 7,  DataA[1], 2);
    OLED_ShowHexNum(2, 10, DataA[2], 2);
    OLED_ShowHexNum(2, 13, DataA[3], 2);

    // 第 3 行：显示目标数据 DataB 初始值（全 00）
    OLED_ShowString(3, 1, "B:");
    OLED_ShowHexNum(3, 4,  DataB[0], 2);
    OLED_ShowHexNum(3, 7,  DataB[1], 2);
    OLED_ShowHexNum(3, 10, DataB[2], 2);
    OLED_ShowHexNum(3, 13, DataB[3], 2);

    // 第 4 行：初始为空（留作状态提示）
    OLED_ShowString(4, 1, "Status: Ready   ");

    // 初始化 DMA（注意：函数名是 MyDMA_Init）
    MyDMA_Init((uint32_t)DataA, (uint32_t)DataB, 4);

    // 延迟 2 秒，让用户看清初始状态
    Delay_ms(2000);

    // 第 4 行：显示“正在传输”，与 A/B 行标签对齐
    OLED_ShowString(4, 1, "Status: Running ");

    // 启动 DMA 传输
    MyDMA_Enable();

    // 轮询等待传输完成
    while (DMA_GetFlagStatus(MYDMA_FLAG_TC) == RESET);

    // 传输完成后的处理
    DMA_ClearFlag(MYDMA_FLAG_TC);   // 清标志
    MyDMA_Disable();               // 关闭 DMA

    // 更新第 3 行：显示传输后的 DataB（现在为 01 02 03 04）
    OLED_ShowHexNum(3, 4,  DataB[0], 2);
    OLED_ShowHexNum(3, 7,  DataB[1], 2);
    OLED_ShowHexNum(3, 10, DataB[2], 2);
    OLED_ShowHexNum(3, 13, DataB[3], 2);

    // 第 4 行：显示完成提示，保持对齐风格
    OLED_ShowString(4, 1, "Status: Done!   ");

    while (1)
    {
        // 可后续添加按键重新传输等功能
    }
}