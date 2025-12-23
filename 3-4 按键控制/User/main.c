#include "stm32f10x.h"                 // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h" 
#include "Key.h"

uint8_t KeyNum;

int main(void) {
    LED_Init();
    Key_Init();
    
    while(1) {
        uint8_t KeyNum = Key_GetNum();
        if(KeyNum == 1) {
            LED1_Turn();  // 按一次只翻转一次
        } else if(KeyNum == 2) {
            LED2_Turn();  // 按一次只翻转一次
        }
    }
}

