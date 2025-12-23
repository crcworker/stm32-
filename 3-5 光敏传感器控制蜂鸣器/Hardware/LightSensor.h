#ifndef __LIGHT_SENSOR_H
#define __LIGHT_SENSOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f10x.h"  // 包含标准外设库定义

/* 函数声明 -------------------------------------------*/

/**
  * @brief  初始化光敏传感器硬件（PB13引脚）
  * @note   配置为上拉输入模式，默认无光照时引脚为高电平
  */
void LightSensor_Init(void);

/**
  * @brief  获取当前光照状态
  * @retval uint8_t 
  *         @arg 0: 检测到光照（引脚低电平）
  *         @arg 1: 无光照（引脚高电平）
  */
uint8_t LightSensor_Get(void);

#ifdef __cplusplus
}
#endif

#endif /* __LIGHT_SENSOR_H */