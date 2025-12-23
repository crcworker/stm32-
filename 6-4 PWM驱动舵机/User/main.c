#include "stm32f10x.h"                 // Device header
#include "Delay.h"
#include "Beep.h"
#include "LED.h" 
#include "Key.h"
#include "OLED.h"
#include "Servo.h"

uint8_t KeyNum;
float Angle;
uint8_t Flag;


int main() {
	
	OLED_Init();
	Key_Init(); 
	Servo_Init();
	Angle = 90;
	Servo_SetAngle(Angle);
	OLED_ShowString(1,1,"Angle:");
	
    while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1 && Flag==0)
		{
			Angle +=10;
			if (Angle >180 )
			{
				Flag =1 ;
			}
		}
		if(KeyNum == 1 && Flag==1)
		{
			Angle -=10;
			if (Angle <0 )
			{
				Flag =0 ;
			}
		}
		Servo_SetAngle(Angle);
		OLED_ShowNum(1,7,Angle,3);

	}
}  

