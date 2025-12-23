#ifndef __PWM_H
#define __PWM_H

void PWM_Init(void);
void TIM2_PWM_SetCompare1(uint16_t Compare);
void TIM2_PWM_SetCompare2(uint16_t Compare);
void TIM2_PWM_SetCompare3(uint16_t Compare);

#endif