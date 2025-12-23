#include "stm32f10x.h"      // STM32F1系列器件头文件
#include "Delay.h"          // 延时函数头文件
#include "ADC.h"            // ADC驱动头文件
#include "OLED.h"           // OLED显示驱动头文件



// 用于显示的电压整数值（单位：0.01V，例如 3.30V → 330）
uint16_t Volt_Int[4];

int main(void)
{
    /* ==================== 1. 外设初始化 ==================== */
    OLED_Init();                    // 初始化OLED显示屏
    
    ADC1_Single_Init();             // 初始化ADC1为单次、非扫描模式（支持手动切换通道）

    /* ==================== 2. OLED静态文字显示 ==================== */
    // 显示4个通道的电压标签（固定文字）
    OLED_ShowString(1, 1, "V0:");    // PA0 电压
    OLED_ShowString(2, 1, "V1:");    // PA1 电压
    OLED_ShowString(3, 1, "V2:");    // PA2 电压
    OLED_ShowString(4, 1, "V3:");    // PA3 电压
    
    // 显示单位 "V"（固定在每行末尾）
    OLED_ShowString(1, 10, "V");
    OLED_ShowString(2, 10, "V");
    OLED_ShowString(3, 10, "V");
    OLED_ShowString(4, 10, "V");

    /* ==================== 3. 主循环：采样 → 计算电压 → 刷新显示 ==================== */
    while(1)
    {
				AD_GetSingleChannelValue();
/* 在OLED上分别显示ADValues[0]~ADValues[3]的原始值（4位十进制数） */
    // 第1行显示 V0 对应的 AD 值（列5开始，显示4位，不足补0）
    OLED_ShowNum(1, 5, AD_Value[0], 4);

    // 第2行显示 V1 对应的 AD 值
    OLED_ShowNum(2, 5, AD_Value[1], 4);

    // 第3行显示 V2 对应的 AD 值
    OLED_ShowNum(3, 5, AD_Value[2], 4);

    // 第4行显示 V3 对应的 AD 值
    OLED_ShowNum(4, 5, AD_Value[3], 4);

    /* 适当延时，避免刷新太快导致屏幕闪烁或CPU占用过高 */
    Delay_ms(200);
    }
}