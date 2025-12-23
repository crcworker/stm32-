#include "Serial.h"


uint8_t Serial_RxData;
uint8_t Serial_RxFlag;

uint8_t Serial_TxPacket[4];
uint8_t Serial_RxPacket[4];


/**
 * @brief 初始化USART1 (PA9: TX, PA10: RX)
 *        波特率固定为9600，8N1，无硬件流控
 */
void Serial_Init(void)
{
    /* 1. 使能外设时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    /* 2. 配置GPIO */
    GPIO_InitTypeDef GPIO_InitStructure;

    // PA9: TX - 复用推挽输出
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // PA10: RX - 浮空输入
    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 3. 配置USART参数 */
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate            = 9600;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;

    USART_Init(USART1, &USART_InitStructure);
		
		USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);  // 使能接收中断
		
		
		// NVIC 配置（先分组，再初始化通道）
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  // 全局分组（只调用一次）

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;         // 响应优先级（数值小优先高）
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* 4. 使能USART */
    USART_Cmd(USART1, ENABLE);
}

/**
 * @brief 通过串口发送一个字节（阻塞等待发送完成）
 * @param Data: 要发送的字节 (0~255)
 */
void Serial_SendByte(uint8_t Data)
{
    USART_SendData(USART1, Data);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC)  == RESET);
}

/**
 * @brief 通过USART1接收一个字节（阻塞等待数据到来）
 * @retval 接收到的字节
 */
uint8_t USART1_ReceiveByte(void)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == RESET);
    return (uint8_t)USART_ReceiveData(USART1);
}

/**
 * @brief 通过串口发送一个 uint8_t 数组
 * @param Array:  指向要发送的 uint8_t 数组首地址
 * @param Length: 数组长度（字节数）
 */
void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
    uint16_t i;
    for (i = 0; i < Length; i++)
    {
        Serial_SendByte(Array[i]);
    }
}

/**
 * @brief 通过串口发送一个以'\0'结尾的字符串
 * @param String: 指向要发送的字符串（C风格字符串）
 */
void Serial_SendString(char *String)
{
    uint8_t i = 0;
    for (i = 0; String[i] != '\0'; i++)
    {
        Serial_SendByte((uint8_t)String[i]);
    }
}

/**
 * @brief 通过串口发送一个32位无符号整数（十进制形式）
 * @param Number: 要发送的32位数字 (0 ~ 4294967295)
 * @param Length: 指定的显示位数（0=自动长度；>0=固定位数，不足补0）
 */
void Serial_SendNumber(uint32_t Number, uint8_t Length)
{
    char buf[12];
    uint8_t i = 0;
    uint8_t digit_count = 0;

    if (Number == 0)
    {
        if (Length == 0) Length = 1;
        do
        {
            Serial_SendByte('0');
            Length--;
        } while (Length > 0);
        return;
    }

    while (Number != 0)
    {
        buf[i++] = (Number % 10) + '0';
        Number /= 10;
        digit_count++;
    }

    uint8_t leading_zeros = (Length > digit_count) ? (Length - digit_count) : 0;
    while (leading_zeros--)
    {
        Serial_SendByte('0');
    }

    while (i > 0)
    {
        Serial_SendByte(buf[--i]);
    }
}

int fputc(int ch , FILE *f)
{
	Serial_SendByte(ch);
	return ch;
}



/**
 * @brief 格式化发送数据到串口（类似printf，但直接用串口发送）
 * @param format: 格式化字符串（如 "Value: %d, Temp: %.2f\r\n"）
 * @param ...   : 可变参数
 * @note 内部使用 sprintf 格式化到缓冲区，再发送
 *       缓冲区大小 128 字节（足够大多数调试使用）
 */
void Serial_Printf(const char *format, ...)
{
    char buffer[128];  // 缓冲区大小，可根据需要调整（太大占RAM）

    va_list args;
    va_start(args, format);
    
    vsprintf(buffer, format, args);  // 格式化到缓冲区
    
    va_end(args);

    Serial_SendString(buffer);  // 通过你的 Serial_SendString 发送
}

uint8_t Serial_GetRxFlag(void)
{
	if(Serial_RxFlag ==1)
	{
		Serial_RxFlag = 0;
		return 1;
	}
	return 0;
}

void Serial_SendPacket(void)
{
	Serial_SendByte(0xFF);
	Serial_SendArray(Serial_TxPacket,4);
	Serial_SendByte(0xFE);
	
}

void USART1_IRQHandler(void)
{
    static uint8_t RxState = 0;   // 状态机状态：0-等待包头，1-接收数据，2-等待包尾
    static uint8_t pRxPacket = 0; // 接收数据指针索引

    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) 
    {
        uint8_t RxData = USART_ReceiveData(USART1); // 读取接收到的一个字节

        /* 状态机逻辑 */
        if (RxState == 0)           // 状态0：寻找包头 0xFF
        {
            if (RxData == 0xFF)
            {
                RxState = 1;        // 发现包头，切换到接收数据状态
                pRxPacket = 0;      // 清空指针
            }
        }
        else if (RxState == 1)      // 状态1：接收固定长度的数据（4字节）
        {
            Serial_RxPacket[pRxPacket++] = RxData;
            if (pRxPacket >= 4)     // 接收完4个字节
            {
                RxState = 2;        // 切换到等待包尾状态
            }
        }
        else if (RxState == 2)      // 状态2：验证包尾 0xFE
        {
            if (RxData == 0xFE)     // 包尾匹配成功
            {
                RxState = 0;        // 回到初始状态
                Serial_RxFlag = 1;  // 置接收完成标志位
            }
            else                    // 包尾不匹配（可能是数据错误或干扰）
            {
                RxState = 0;        // 重置状态机
            }
        }

        // 清除中断标志位（读取 DR 寄存器后通常会自动清除，手动清除更保险）
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}
