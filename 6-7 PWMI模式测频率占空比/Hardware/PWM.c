#include "stm32f10x.h"                      // 包含STM32F10x系列标准外设库头文件

void PWM_Init(void)
{
    /*------------------- 1. 时钟使能 -------------------*/
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);     // 使能 TIM2 定时器时钟（挂在 APB1 总线）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);    // 使能 GPIOA 时钟（TIM2 部分通道默认映射在 PA 口）

    // RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);         // 如果需要重映射才打开 AFIO 时钟
    // GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM2,ENABLE);        // 部分重映射 TIM2（例如把 CH1/CH2 映射到 PB 口）
    // GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);    // 关闭 JTAG，释放引脚（可选）

    /*------------------- 2. GPIO 配置 -------------------*/
    GPIO_InitTypeDef GPIO_InitStructure;                         // 定义 GPIO 初始化结构体
    
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;             // 复用推挽输出（定时器输出 PWM 必须用这个模式）
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0;                  // 使用 PA0（对应 TIM2_CH1，默认映射）
    // 如果你想同时用 CH2，需要再加 | GPIO_Pin_1（PA1）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;            // 输出速度 50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);                       // 把配置写入 GPIOA 寄存器

    /*------------------- 3. 定时器基本参数配置 -------------------*/
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;              // 定义定时器基本初始化结构体
    
    TIM_TimeBaseInitStruct.TIM_ClockDivision     = TIM_CKD_DIV1;      // 时钟分频系数，只影响死区和数字滤波器，这里不分频
    TIM_TimeBaseInitStruct.TIM_CounterMode       = TIM_CounterMode_Up; // 向上计数模式
    TIM_TimeBaseInitStruct.TIM_Period            = 100 - 1;           // ARR 自动重装值 = 99 → 计数 0~99 共 100 次
    TIM_TimeBaseInitStruct.TIM_Prescaler         = 720 - 1;           // PSC 预分频值 = 719 → 分频系数 720
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;                  // 重复计数器（仅高级定时器使用），这里填 0
    
    /* 频率计算说明（系统时钟 72MHz）：
       定时器时钟 = 72MHz
       计数时钟    = 72MHz / (719+1) = 72MHz / 720 = 100kHz
       PWM 频率    = 100kHz / (99+1) = 100kHz / 100 = 1kHz                */
    
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);            // 把配置写入 TIM2 定时器

    /*------------------- 4. PWM 输出通道配置 -------------------*/
    TIM_OCInitTypeDef TIM_OCInitStructure;                      // 定义输出比较（OC）初始化结构体
    
    TIM_OCStructInit(&TIM_OCInitStructure);                     // 先用库函数把结构体全部填 0，避免遗漏
    
    TIM_OCInitStructure.TIM_OCMode       = TIM_OCMode_PWM1;     // PWM 模式 1（计数小于 CCR 时高电平）
    TIM_OCInitStructure.TIM_OCPolarity   = TIM_OCPolarity_High; // 输出极性高（高电平有效）
    TIM_OCInitStructure.TIM_OutputState  = TIM_OutputState_Enable; // 使能通道输出
    TIM_OCInitStructure.TIM_Pulse        = 0;                   // CCR 初始值 = 0 → 初始占空比 0%
    
    TIM_OC1Init(TIM2, &TIM_OCInitStructure);                    // 配置 TIM2 通道 1 为 PWM 输出（对应 PA0）
    TIM_OC2Init(TIM2, &TIM_OCInitStructure);                    // 配置 TIM2 通道 2 为 PWM 输出（对应 PA1，默认映射）

    /* 注意：如果只用通道 1，可以删掉 TIM_OC2Init 那行；如果要同时用通道 2，还要在 GPIO 配置里加上 GPIO_Pin_1 */

    /*------------------- 5. 启动定时器 -------------------*/
    TIM_Cmd(TIM2, ENABLE);                                      // 使能 TIM2 定时器，开始计数和输出 PWM
}

/**
 * @brief  设置 TIM2 通道 1 的 PWM 比较值（即调节占空比）
 * @param  Compare: 比较值，范围 0 ~ (ARR值)，即 0~99
 * @retval 无
 */
void TIM2_PWM_SetCompare1(uint16_t Compare)
{
    // 可选：加入范围检查，防止溢出
    // if (Compare > 99) Compare = 99;
    TIM_SetCompare1(TIM2, Compare);          // 直接写入 CCR1 寄存器，立即改变占空比
}

/**
 * @brief  设置 TIM2 通道 2 的 PWM 比较值
 * @param  Compare: 比较值，范围 0 ~ 99
 * @retval 无
 */
void TIM2_PWM_SetCompare2(uint16_t Compare)
{
    TIM_SetCompare2(TIM2, Compare);
}

/**
 * @brief  动态修改 TIM2 的预分频器值（从而改变 PWM 频率）
 * @param  Prescaler: 新的预分频系数（实际写入寄存器的是 Prescaler-1）
 * @retval 无
 */
void PWM_SetPrescaler(uint16_t Prescaler)
{
    // 立即更新预分频器值（不等待更新事件）
    TIM_PrescalerConfig(TIM2, Prescaler - 1, TIM_PSCReloadMode_Immediate);
    // 例如调用 PWM_SetPrescaler(720);  → 频率恢复为 1kHz
    // 调用 PWM_SetPrescaler(72);   → 频率变成 10kHz（72MHz/72/100）
}