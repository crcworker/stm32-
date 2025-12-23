#include "stm32f10x.h"      // STM32F1系列器件头文件
#include "Delay.h"          // 延时函数头文件
#include "ADC.h"            // ADC驱动头文件
#include "OLED.h"           // OLED显示驱动头文件

/* ==================== 全局变量 ==================== */
// 存储4个通道的原始ADC值（12位，0~4095）
uint16_t ADValues[4];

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
        // 依次采样PA0~PA3四个通道的ADC值
        AD_GetMultiChannelValue(ADValues);

        // 计算并显示每个通道的电压（格式：x.xx V）
        for(uint8_t i = 0; i < 4; i++)
        {
            // 计算电压：AD值 * 3.3 / 4095 → 放大100倍转为整数（单位0.01V）
            // 使用 3.3f 和 4095.0f 确保浮点精度
            Volt_Int[i] = (uint16_t)((ADValues[i] * 3.3f / 4095.0f) * 100);

            // 显示整数部分（例如 3）
            OLED_ShowNum(i + 1, 5, Volt_Int[i] / 100, 1);
            
            // 显示小数点
            OLED_ShowChar(i + 1, 6, '.');
            
            // 显示小数部分（2位，不足补0，例如 30）
            OLED_ShowNum(i + 1, 7, Volt_Int[i] % 100, 2);
        }

        // 刷新间隔300ms，数值稳定且观看舒适
        Delay_ms(300);
    }
}