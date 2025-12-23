#ifndef __LED_H
#define __LED_H

#ifdef __cplusplus
extern "C" {
#endif

/* 初始化函数 ---------------------------------*/
void LED_Init(void);  // 初始化PA1和PA2引脚

/* LED1控制函数（PA1引脚）---------------------*/
void LED1_ON(void);    // 点亮LED1
void LED1_OFF(void);   // 熄灭LED1
void LED1_Turn(void);  // 翻转LED1状态

/* LED2控制函数（PA2引脚）---------------------*/
void LED2_ON(void);    // 点亮LED2
void LED2_OFF(void);   // 熄灭LED2
void LED2_Turn(void);  // 翻转LED2状态

#ifdef __cplusplus
}
#endif

#endif /* __LED_H */