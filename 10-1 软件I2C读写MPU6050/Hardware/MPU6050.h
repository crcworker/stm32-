#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f10x.h"
#include "MPU6050RegAddr.h"

// MPU6050 默认设备地址
#define MPU6050_ADDR         0xD0

// 常用寄存器地址定义
#define MPU6050_SMPLRT_DIV   0x19    // 采样率分频
#define MPU6050_CONFIG       0x1A    // 配置寄存器
#define MPU6050_GYRO_CONFIG  0x1B    // 陀螺仪配置
#define MPU6050_ACCEL_CONFIG 0x1C    // 加速度计配置
#define MPU6050_PWR_MGMT_1   0x6B    // 电源管理1
#define MPU6050_WHO_AM_I     0x75    // 器件ID寄存器 (默认返回0x68)

/* 函数声明 */
void MPU6050_Init(void);
void MPU6050_W_Reg(uint8_t RegAddr, uint8_t Data);
uint8_t MPU6050_R_Reg(uint8_t RegAddr);
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
                     int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ);
uint8_t MPU6050_GetID(void);
#endif