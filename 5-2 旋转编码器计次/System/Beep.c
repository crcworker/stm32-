#include "stm32f10x.h"
#include "Delay.h"

void Beep(uint32_t duration_ms) {
    GPIO_ResetBits(GPIOB, GPIO_Pin_12);
    Delay_ms(duration_ms);
    GPIO_SetBits(GPIOB, GPIO_Pin_12);
}