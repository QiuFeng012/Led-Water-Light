#include "stm32f10x.h"                  // Device header
#include "PWM.h"

void Servo_Init(void){
	PWM1_Init();
	PWM_SetCompare1(1500);
}

void Servo_SetAngle(float Angle){
	
	PWM_SetCompare1(1500+Angle / 180 * 2000);
}
