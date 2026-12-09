#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "Timer.h"

uint8_t Led_Breath_Level = 0;
uint8_t Led_Breath_Cnt = 0;
uint16_t Led_Pin[5] = {GPIO_Pin_3,GPIO_Pin_4,GPIO_Pin_5,GPIO_Pin_6,GPIO_Pin_7};


void Led_Init(void){
	
	PWM2_Init();		//PA6…Ë÷√Œ™∫ÙŒ¸µ∆
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstructure;
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	
	GPIO_SetBits(GPIOA,GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7);
	PWM_SetCompare2(0);
}

void Led_Breath(void){
	
	if(Led_Breath_5ms_Flag){
		Led_Breath_5ms_Flag = 0;
		Led_Breath_Cnt++;
		if(Led_Breath_Cnt <= 100){
			PWM_SetCompare2(Led_Breath_Level++);
		}
		else if(Led_Breath_Cnt > 100 && Led_Breath_Cnt <= 200){
			PWM_SetCompare2(Led_Breath_Level--);
		}
		else if(Led_Breath_Cnt > 200){
			Led_Breath_Cnt = 0;
		}
	}
	
}

void Led_Goal_On(void){
	PWM_SetCompare2(50);
}

void Led_Goal_Off(void){
	PWM_SetCompare2(0);
}

void Ledx_Turn_On(uint8_t Num){
	if(Num != 4){
		GPIO_ResetBits(GPIOA,Led_Pin[Num-1]);
	}
}

void Ledx_Turn_Off(uint8_t Num){
	if(Num != 4){
		GPIO_SetBits(GPIOA,Led_Pin[Num-1]);
	}
}

