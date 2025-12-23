#include "stm32f10x.h"
#include "Delay.h"
#include "ADC.h"
#include "OLED.h"

uint16_t ADValue;
float Voltage;
uint16_t Voltage_Int;

int main(void)
{
    OLED_Init();
    ADC1_Continuous_Init();                // 使用连续模式初始化
    
    OLED_ShowString(1, 1, "ADValue:");
    OLED_ShowString(2, 1, "Voltage:   V");

    while(1)
    {
        ADValue = AD_GetContinuousValue(); // 直接读取最新值（非常快）
        
        Voltage = (float)ADValue * 3.3f / 4095.0f;
        Voltage_Int = (uint16_t)(Voltage * 100);

        OLED_ShowNum(1, 9, ADValue, 4);
        OLED_ShowNum(2, 9, Voltage_Int / 100, 1);
        OLED_ShowChar(2, 10, '.');
        OLED_ShowNum(2, 11, Voltage_Int % 100, 2);

        Delay_ms(100);  // 控制显示刷新速率即可
    }
}

//#include "stm32f10x.h"
//#include "Delay.h"
//#include "ADC.h"
//#include "OLED.h"

//uint16_t ADValue;
//float Voltage;
//uint16_t Voltage_Int;  // 用于显示的整数部分（单位：0.01V）

//int main(void)
//{
//    OLED_Init();
//    ADC1_Single_Init();
//    
//    OLED_ShowString(1, 1, "ADValue:");
//    OLED_ShowString(2, 1, "Voltage:   V");  // 多留空格覆盖旧数据
//    
//    while(1)
//    {
//        ADValue = AD_GetAverageValue();           // 获取10次平均值
//        
//        Voltage = (float)ADValue * 3.3f / 4095.0f; // 计算真实电压（建议加f后缀提高精度）
//        
//        Voltage_Int = (uint16_t)(Voltage * 100);   // 转换为整数：3.234V → 323
//        
//        OLED_ShowNum(1, 9, ADValue, 4);            // 显示 ADC 值：如 1234
//        
//        // 显示电压：x.xx V 格式（如 3.30）
//        OLED_ShowNum(2, 9, Voltage_Int / 100, 1);      // 整数部分（如 3）
//        OLED_ShowChar(2, 10, '.');                     // 小数点
//        OLED_ShowNum(2, 11, Voltage_Int % 100, 2);     // 小数部分（如 30，占2位，不足补0）
//        
//        Delay_ms(100);  // 刷新间隔，数值更稳定，也避免屏幕闪烁太快
//    }
//}