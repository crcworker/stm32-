#ifndef __BUZZER_H
#define __BUZZER_H

#ifdef __cplusplus
extern "C" {
#endif

/* 蜂鸣器初始化函数 ---------------------------------*/
/**
  * @brief  初始化PB12引脚为推挽输出模式
  * @note   默认初始化后蜂鸣器处于关闭状态
  */
void Buzzer_Init(void);

/* 基础控制函数 -----------------------------------*/
/**
  * @brief  开启蜂鸣器（低电平触发）
  */
void Buzzer_ON(void);

/**
  * @brief  关闭蜂鸣器（高电平停止）
  */
void Buzzer_OFF(void);

/**
  * @brief  翻转蜂鸣器当前状态
  */
void Buzzer_Toggle(void);

/* 高级控制函数 -----------------------------------*/
/**
  * @brief  发出指定时长的蜂鸣声
  * @param  duration_ms: 蜂鸣持续时间（单位：毫秒）
  * @note   依赖Delay_ms()延时函数的正确实现
  */
void Buzzer_Beep(uint16_t duration_ms);

#ifdef __cplusplus
}
#endif

#endif /* __BUZZER_H */