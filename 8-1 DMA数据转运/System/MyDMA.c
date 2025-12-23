#include "MyDMA.h"

/**
 * @brief  初始化 DMA1 Channel1 为内存到内存传输模式
 * @param  AddrA: 源地址（可以是内存或其他外设寄存器）
 * @param  AddrB: 目标地址（通常为内存缓冲区）
 * @param  Size:  初始传输数据单元个数（1 ~ 65535）
 * @note   该函数只需调用一次，完成通道完整配置
 */
void MyDMA_Init(uint32_t AddrA, uint32_t AddrB, uint16_t Size)
{
    /* 1. 使能 DMA1 时钟 */
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

    /* 2. 配置 DMA 初始化结构体 */
    DMA_InitTypeDef DMA_InitStructure;
    DMA_StructInit(&DMA_InitStructure);  // 先填充默认值

    /* 3. 外设（源）相关配置 */
    DMA_InitStructure.DMA_PeripheralBaseAddr = AddrA;                    // 源地址
    DMA_InitStructure.DMA_PeripheralInc      = DMA_PeripheralInc_Enable; // 源地址递增
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte; // 字节传输

    /* 4. 内存（目标）相关配置 */
    DMA_InitStructure.DMA_MemoryBaseAddr     = AddrB;                    // 目标地址
    DMA_InitStructure.DMA_MemoryInc          = DMA_MemoryInc_Enable;     // 目标地址递增
    DMA_InitStructure.DMA_MemoryDataSize     = DMA_MemoryDataSize_Byte;  // 字节传输

    /* 5. 传输参数 */
    DMA_InitStructure.DMA_BufferSize = Size;                             // 初始传输次数

    /* 6. 通用配置 */
    DMA_InitStructure.DMA_Mode     = DMA_Mode_Normal;     // 正常模式（非循环）
    DMA_InitStructure.DMA_Priority = DMA_Priority_Medium; // 中等优先级
    DMA_InitStructure.DMA_M2M      = DMA_M2M_Enable;      // 启用内存到内存传输

    /* 7. 应用配置到硬件通道 */
    DMA_Init(MYDMA_CHANNEL, &DMA_InitStructure);
}

/**
 * @brief  重新设置传输次数并启动传输，阻塞等待完成
 * @param  Size: 新的传输数据单元个数（1 ~ 65535）
 */
void MyDMA_Transfer(uint16_t Size)
{
    /* 1. 关闭通道，确保可以安全修改计数器 */
    DMA_Cmd(MYDMA_CHANNEL, DISABLE);

    /* 2. 清除上次传输完成标志，防止误判 */
    DMA_ClearFlag(MYDMA_FLAG_TC);

    /* 3. 设置新的传输数据量 */
    DMA_SetCurrDataCounter(MYDMA_CHANNEL, Size);

    /* 4. 重新使能通道，启动传输 */
    DMA_Cmd(MYDMA_CHANNEL, ENABLE);

    /* 5. 阻塞等待本次传输完成 */
    while (DMA_GetFlagStatus(MYDMA_FLAG_TC) == RESET);

    /* 6. 清除传输完成标志，准备下次传输 */
    DMA_ClearFlag(MYDMA_FLAG_TC);
}

/**
 * @brief  仅启动 DMA 传输（不修改参数）
 */
void MyDMA_Enable(void)
{
    DMA_ClearFlag(MYDMA_FLAG_TC);
    DMA_Cmd(MYDMA_CHANNEL, ENABLE);
}

/**
 * @brief  关闭 DMA 通道
 */
void MyDMA_Disable(void)
{
    DMA_Cmd(MYDMA_CHANNEL, DISABLE);
}