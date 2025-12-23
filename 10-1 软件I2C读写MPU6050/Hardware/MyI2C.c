#include "stm32f10x.h"                  // Device header
#include "Delay.h"   

void MyI2C_W_SCL(uint8_t Bitvalue)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_10,(BitAction)Bitvalue);
	Delay_us(10);
}

void MyI2C_W_SDA(uint8_t Bitvalue)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)Bitvalue);
	Delay_us(10);
}

uint8_t MyI2C_R_SDA(void)
{
	uint8_t BitValue;
	BitValue = GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11);
	Delay_us(10);
	return BitValue;
}


void MyI2C_Init(void)
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_10 | GPIO_Pin_11);
	
}

void MyI2C_Start(void)
{
	MyI2C_W_SDA(1);
	MyI2C_W_SCL(1);
	
	MyI2C_W_SDA(0);
	MyI2C_W_SCL(0);
}

void MyI2C_Stop(void)
{
	MyI2C_W_SDA(0);
	MyI2C_W_SCL(1);
	
	MyI2C_W_SDA(1);
}

void MyI2C_SendByte(uint8_t Byte)
{
    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        // 1. 将 Byte 的最高位提取出来并写入 SDA
        // (Byte & (0x80 >> i)) 会随着循环依次变为检查第 7 位, 第 6 位...
        // 也可以写成：MyI2C_W_SDA(!!(Byte & (0x80 >> i))); 确保结果是 0 或 1
        MyI2C_W_SDA(Byte & (0x80 >> i)); 
        
        // 2. 产生 SCL 高电平脉冲，通知从机读取数据
        MyI2C_W_SCL(1);
        
        // 3. 产生 SCL 低电平，为下一位数据的准备做铺垫
        MyI2C_W_SCL(0);
    }
}

uint8_t MyI2C_ReadByte(void)
{
    uint8_t i, Byte = 0x00;
    
    // 确保 SDA 被释放（拉高），由从机控制电平
    MyI2C_W_SDA(1);
    
    for (i = 0; i < 8; i++)
    {
        // 1. SCL 高电平，此时 SDA 电平稳定，可以读取
        MyI2C_W_SCL(1);
        
        // 2. 如果读取到高电平，就将 Byte 对应位置 1
        if (MyI2C_R_SDA() == 1)
        {
            Byte |= (0x80 >> i); 
        }
        
        // 3. SCL 低电平，通知从机准备下一位数据
        MyI2C_W_SCL(0);
    }
    
    return Byte;
}
	
void MyI2C_SendAck(uint8_t Ackbit)
{
	MyI2C_W_SDA(Ackbit);
	MyI2C_W_SCL(1);
	MyI2C_W_SCL(0);
}

uint8_t MyI2C_ReceiveAck(void)
{
    uint8_t AckBit;
    MyI2C_W_SDA(1);      // 1. 主机释放 SDA 控制权
    MyI2C_W_SCL(1);      // 2. SCL 拉高，读取此时从机给出的 SDA 电平
    AckBit = MyI2C_R_SDA(); // 3. 读取 (0 表示从机给了应答)
    MyI2C_W_SCL(0);      // 4. SCL 拉低，结束应答位处理
    return AckBit;
}

/**
  * 函    数：I2C地址扫描
  * 参    数：FoundAddrArray - 用于存储发现地址的数组指针
  * 参    数：MaxSize - 数组的最大容量
  * 返 回 值：找到的设备总数
  */
uint8_t MyI2C_Scan(uint8_t *FoundAddrArray, uint8_t MaxSize)
{
    uint8_t addr;
    uint8_t count = 0;

    for (addr = 0x01; addr <= 0x7F; addr++) 
    {
        uint8_t sendByte = addr << 1; // 7位地址转8位写格式
        
        MyI2C_Start();
        MyI2C_SendByte(sendByte);
        uint8_t Ack = MyI2C_ReceiveAck();
        MyI2C_Stop();

        if (Ack == 0) // 收到应答
        {
            if (count < MaxSize) 
            {
                FoundAddrArray[count] = sendByte;
                count++;
            }
        }
        Delay_ms(5); // 稍微停顿，增加稳定性
    }
    return count;
}
	