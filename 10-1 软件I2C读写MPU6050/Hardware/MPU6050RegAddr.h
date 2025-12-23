#ifndef __MPU6050_REG_H
#define __MPU6050_REG_H

/**
  * 标记说明：
  * W: 可写 (Write) | R: 可读 (Read) | WR: 可读可写
  */

// --- 自定义/配置寄存器 ---
#define MPU6050_SMPLRT_DIV      0x19    // WR 采样率分频       [Reference1]
#define MPU6050_CONFIG          0x1A    // WR 配置寄存器       [Reference2]
#define MPU6050_GYRO_CONFIG     0x1B    // WR 陀螺仪配置       [Reference3]
#define MPU6050_ACCEL_CONFIG    0x1C    // WR 加速度计配置     [Reference4]

// --- 加速度计原始数据 (操作对象：加速度计X/Y/Z轴) ---
#define MPU6050_ACCEL_XOUT_H    0x3B    // R  X轴加速度高8位   [Reference5]
#define MPU6050_ACCEL_XOUT_L    0x3C    // R  X轴加速度低8位
#define MPU6050_ACCEL_YOUT_H    0x3D    // R  Y轴加速度高8位
#define MPU6050_ACCEL_YOUT_L    0x3E    // R  Y轴加速度低8位
#define MPU6050_ACCEL_ZOUT_H    0x3F    // R  Z轴加速度高8位
#define MPU6050_ACCEL_ZOUT_L    0x40    // R  Z轴加速度低8位

// --- 温度传感器数据 (操作对象：内部温度感应器) ---
#define MPU6050_TEMP_OUT_H      0x41    // R  温度高8位       [Reference6]
#define MPU6050_TEMP_OUT_L      0x42    // R  温度低8位

// --- 陀螺仪原始数据 (操作对象：陀螺仪X/Y/Z轴) ---
#define MPU6050_GYRO_XOUT_H     0x43    // R  X轴角速度高8位   [Reference7]
#define MPU6050_GYRO_XOUT_L     0x44    // R  X轴角速度低8位
#define MPU6050_GYRO_YOUT_H     0x45    // R  Y轴角速度高8位
#define MPU6050_GYRO_YOUT_L     0x46    // R  Y轴角速度低8位
#define MPU6050_GYRO_ZOUT_H     0x47    // R  Z轴角速度高8位
#define MPU6050_GYRO_ZOUT_L     0x48    // R  Z轴角速度低8位

// --- 电源与系统管理 (操作对象：芯片状态与时钟) ---
#define MPU6050_PWR_MGMT_1      0x6B    // WR 电源管理1        [Reference8]
#define MPU6050_PWR_MGMT_2      0x6C    // WR 电源管理2        [Reference9]
#define MPU6050_WHO_AM_I        0x75    // R  器件ID           [Reference10]

/* --------------------------------------------------------------------------
 * 寄存器详细描述 (Register Descriptions)
 * --------------------------------------------------------------------------
 * [Reference1] SMPLRT_DIV: 
 * - 功能：通过分频降低数据输出速率。计算公式：Sample Rate = Gyroscope Output Rate / (1 + SMPLRT_DIV)。
 * - 推荐：若需 100Hz 采样率，配合 Reference2 设置为 0x09。
 *
 * [Reference2] CONFIG: 
 * - 功能：配置外部帧同步和数字低通滤波器 (DLPF)。
 * - 效果：DLPF 越强，数据波动越小，但响应延迟会增加。
 * - 推荐：一般设置为 0x06 (5Hz 带宽)，可有效过滤高频振动干扰。
 *
 * [Reference3] GYRO_CONFIG: 
 * - 功能：设置陀螺仪的满量程范围（±250, ±500, ±1000, ±2000 °/s）。
 * - 效果：量程越小，灵敏度越高。
 * - 推荐：入门使用设置为 0x18 (最大量程 ±2000 °/s)，防止转动太快导致数据溢出。
 *
 * [Reference4] ACCEL_CONFIG: 
 * - 功能：设置加速度计的满量程范围（±2g, ±4g, ±8g, ±16g）。
 * - 效果：量程越大，能测量的冲击力越强，但精度会降低。
 * - 推荐：设置为 0x00 (±2g)，对于静态角度测量效果最好。
 *
 * [Reference5] ACCEL_X/Y/Z_OUT: 
 * - 功能：输出 16 位补码形式的重力加速度值。
 * - 注意：受重力影响，静止平放时 Z 轴原始值约为 16384 (±2g量程下)。
 *
 * [Reference6] TEMP_OUT: 
 * - 功能：输出芯片内部温度原始值。
 * - 公式：Temperature in ℃ = (TEMP_OUT / 340) + 36.53。
 *
 * [Reference7] GYRO_X/Y/Z_OUT: 
 * - 功能：输出 16 位补码形式的角速度值。
 * - 注意：静止时数值应接近 0，若偏离较大需进行软件零偏补偿。
 *
 * [Reference8] PWR_MGMT_1: 
 * - 功能：最重要的管理位。包含 DEVICE_RESET (复位), SLEEP (睡眠)。
 * - 推荐：上电后必须写 0x01 以解除睡眠模式，并推荐使用陀螺仪时钟源 (CLKSEL=1) 以获得更高稳定性。
 *
 * [Reference9] PWR_MGMT_2: 
 * - 功能：控制各轴的待机状态。
 * - 推荐：通常写 0x00，即开启所有轴。
 *
 * [Reference10] WHO_AM_I: 
 * - 功能：固定的 ID 寄存器。
 * - 效果：读取值恒为 0x68 (AD0 接地时)。用于程序检测 I2C 总线上是否存在该设备。
 * -------------------------------------------------------------------------- */

#endif