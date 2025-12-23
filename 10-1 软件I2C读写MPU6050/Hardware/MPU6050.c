#include "MPU6050.h"
#include "MyI2C.h"

/**
  * 函    数：MPU6050 写寄存器
  */
void MPU6050_W_Reg(uint8_t RegAddr, uint8_t Data)
{
    MyI2C_Start();  
    MyI2C_SendByte(MPU6050_ADDR);
    MyI2C_ReceiveAck();
    MyI2C_SendByte(RegAddr);
    MyI2C_ReceiveAck();
    MyI2C_SendByte(Data);
    MyI2C_ReceiveAck(); // 建议加上最后一字节的应答接收
    MyI2C_Stop();
}

/**
  * 函    数：MPU6050 读寄存器
  */
uint8_t MPU6050_R_Reg(uint8_t RegAddr)
{
    uint8_t Data;
    
    // 指定地址写
    MyI2C_Start();  
    MyI2C_SendByte(MPU6050_ADDR);
    MyI2C_ReceiveAck();
    MyI2C_SendByte(RegAddr);
    MyI2C_ReceiveAck();
    
    // 重复起始条件进行读取
    MyI2C_Start(); 
    MyI2C_SendByte(MPU6050_ADDR | 0x01); // 读指令
    MyI2C_ReceiveAck();
    Data = MyI2C_ReadByte();
    MyI2C_SendAck(1); // 读取最后一个字节发非应答(NACK)
    MyI2C_Stop();
    
    return Data;
}

/**
  * 函    数：MPU6050 初始化
  */
void MPU6050_Init(void)
{
    MyI2C_Init(); // 初始化底层I2C引脚
	
	MPU6050_W_Reg(MPU6050_PWR_MGMT_1,0x01);
		MPU6050_W_Reg(MPU6050_PWR_MGMT_2,0x00);
	MPU6050_W_Reg(MPU6050_SMPLRT_DIV,0x09);
	MPU6050_W_Reg(MPU6050_CONFIG,0x06);
	MPU6050_W_Reg(MPU6050_GYRO_CONFIG,0x18);
	MPU6050_W_Reg(MPU6050_ACCEL_CONFIG,0x18);
	
}

/**
  * 函    数：MPU6050 获取六轴原始数据
  * 参    数：AccX, AccY, AccZ - 加速度计三个轴的输出指针
  * 参    数：GyroX, GyroY, GyroZ - 陀螺仪三个轴的输出指针
  */
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
                     int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
    uint8_t DataH, DataL;

    // --- 读取加速度计数据 ---
    DataH = MPU6050_R_Reg(MPU6050_ACCEL_XOUT_H); // 0x3B
    DataL = MPU6050_R_Reg(MPU6050_ACCEL_XOUT_L); // 0x3C
    *AccX = (int16_t)((DataH << 8) | DataL);

    DataH = MPU6050_R_Reg(MPU6050_ACCEL_YOUT_H); // 0x3D
    DataL = MPU6050_R_Reg(MPU6050_ACCEL_YOUT_L); // 0x3E
    *AccY = (int16_t)((DataH << 8) | DataL);

    DataH = MPU6050_R_Reg(MPU6050_ACCEL_ZOUT_H); // 0x3F
    DataL = MPU6050_R_Reg(MPU6050_ACCEL_ZOUT_L); // 0x40
    *AccZ = (int16_t)((DataH << 8) | DataL);

    // --- 读取陀螺仪数据 ---
    DataH = MPU6050_R_Reg(MPU6050_GYRO_XOUT_H);  // 0x43
    DataL = MPU6050_R_Reg(MPU6050_GYRO_XOUT_L);  // 0x44
    *GyroX = (int16_t)((DataH << 8) | DataL);

    DataH = MPU6050_R_Reg(MPU6050_GYRO_YOUT_H);  // 0x45
    DataL = MPU6050_R_Reg(MPU6050_GYRO_YOUT_L);  // 0x46
    *GyroY = (int16_t)((DataH << 8) | DataL);

    DataH = MPU6050_R_Reg(MPU6050_GYRO_ZOUT_H);  // 0x47
    DataL = MPU6050_R_Reg(MPU6050_GYRO_ZOUT_L);  // 0x48
    *GyroZ = (int16_t)((DataH << 8) | DataL);
}

uint8_t MPU6050_GetID(void)
{
	return MPU6050_R_Reg(MPU6050_WHO_AM_I);
}
