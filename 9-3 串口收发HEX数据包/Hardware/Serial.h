#ifndef __SERIAL_H
#define __SERIAL_H

#include "stm32f10x.h"
#include <stdio.h>
#include <stdarg.h> // 可变参数需要
extern uint8_t Serial_TxPacket[];
extern uint8_t Serial_RxPacket[];
/**
 * @brief 初始化USART1 (PA9: TX, PA10: RX)
 *        波特率固定为9600，8N1，无硬件流控
 */
void Serial_Init(void);

/**
 * @brief 通过USART1发送一个字节（阻塞等待发送完成）
 * @param Data: 要发送的字节 (0~255)
 */
void Serial_SendByte(uint8_t Data);

/**
 * @brief 通过USART1接收一个字节（阻塞等待数据到来）
 * @retval 接收到的字节
 */
uint8_t USART1_ReceiveByte(void);

void Serial_SendArray(uint8_t *Array, uint16_t Length);
void Serial_SendString(char *String);
void Serial_SendNumber(uint32_t Number, uint8_t Length);
void Serial_Printf(const char *format, ...);
uint8_t Serial_GetRxFlag(void);

void Serial_SendPacket(void);

#endif /* __SERIAL_H */