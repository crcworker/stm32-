#include "stm32f10x.h"                 // Device header
#include "Delay.h"
#include "Beep.h"

int main(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);  // 正确函数
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 ;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 |
//                              GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
//	GPIO_ResetBits(GPIOA,GPIO_Pin_0);
//	GPIO_SetBits(GPIOA,GPIO_Pin_0);
//	GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_RESET);
//	GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);
	
	while(1)
	{
		Beep(500);
		Delay_ms(500);
//        GPIO_ResetBits(GPIOB, GPIO_Pin_12); // 响
//        Delay_ms(100);                       // 持续50ms（可调）
//        GPIO_SetBits(GPIOB, GPIO_Pin_12);   // 停
//        Delay_ms(700);                      // 停100ms

//        // 第二次响
//        GPIO_ResetBits(GPIOB, GPIO_Pin_12); // 响
//        Delay_ms(50);                       // 持续50ms（可调）
//        GPIO_SetBits(GPIOB, GPIO_Pin_12);   // 停
//        Delay_ms(700);                      // 停700ms
//		
//		GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_RESET);
//		Delay_ms(500);
//		GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);
//		Delay_ms(500);
//		
//		GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)0);
//		Delay_ms(500);
//		GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)1);
//		Delay_ms(500);
//		
//		  for(int i = 0; i < 8; i++) {
//            // 熄灭所有LED
//            GPIO_SetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 |
//                         GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7);
//            
//            // 点亮当前LED（低电平有效）
//            GPIO_ResetBits(GPIOA, GPIO_Pin_0 << i); // 等价于 GPIO_Pin_0到GPIO_Pin_7
//            
//            Delay_ms(200); // 延时200ms8
		
	}
}

