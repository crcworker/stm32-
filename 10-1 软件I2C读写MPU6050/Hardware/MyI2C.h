#ifndef __MYI2C_H
#define __MYI2C_H

#include "stm32f10x.h"                  // 包含设备头文件以识别 uint8_t 等类型

/* 硬件初始化 */
void MyI2C_Init(void);

/* I2C 协议基本时序单元 */
void MyI2C_Start(void);
void MyI2C_Stop(void);

/* I2C 字节传输 */
void MyI2C_SendByte(uint8_t Byte);
uint8_t MyI2C_ReadByte(void);

/* I2C 应答处理 */
void MyI2C_SendAck(uint8_t Ackbit);
uint8_t MyI2C_ReceiveAck(void);

/* I2C 辅助功能 */
uint8_t MyI2C_Scan(uint8_t *FoundAddrArray, uint8_t MaxSize);

#endif