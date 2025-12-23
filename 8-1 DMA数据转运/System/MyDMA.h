#ifndef __MYDMA_H
#define __MYDMA_H

#include "stm32f10x.h"

/* DMA1 Channel1 相关宏定义（便于后续修改通道） */
#define MYDMA_CHANNEL       DMA1_Channel1
#define MYDMA_FLAG_TC       DMA1_FLAG_TC1    // 传输完成标志

/**
 * @brief  初始化 DMA1 Channel1 为内存到内存传输模式
 * @param  AddrA: 源地址（可以是内存或其他外设寄存器）
 * @param  AddrB: 目标地址（通常为内存缓冲区）
 * @param  Size:  初始传输数据单元个数（1 ~ 65535）
 * @note   该函数只需调用一次，完成通道完整配置
 */
void MyDMA_Init(uint32_t AddrA, uint32_t AddrB, uint16_t Size);

/**
 * @brief  重新设置传输数据量并立即启动一次新的传输（阻塞直到完成）
 * @param  Size: 新的传输数据单元个数（1 ~ 65535）
 * @note   - 仅修改传输计数器，不改变源/目标地址
 *         - 适用于源和目标地址固定、但每次传输长度不同的场景
 *         - 函数内部会等待传输完成并清除标志，调用后即可安全进行下一次传输
 *         - 调用前必须已执行 MyDMA_Init 初始化
 */
void MyDMA_Transfer(uint16_t Size);

/**
 * @brief  仅启动 DMA 传输（不修改任何参数）
 * @note   适用于已配置好所有参数、仅需手动控制启动的场景
 */
void MyDMA_Enable(void);

/**
 * @brief  关闭 DMA 通道
 */
void MyDMA_Disable(void);

#endif /* __MYDMA_H */