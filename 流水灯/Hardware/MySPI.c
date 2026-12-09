#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "MySPI.h"

void MySPI_W_NSS(uint8_t BitValue){
	GPIO_WriteBit(GPIOB,NSS_Pin,(BitAction)BitValue);
}

void MySPI_W_SCK(uint8_t BitValue){
	GPIO_WriteBit(GPIOB,SCK_Pin,(BitAction)BitValue);
}

void MySPI_W_MISO(uint8_t BitValue){
	GPIO_WriteBit(GPIOB,MISO_Pin,(BitAction)BitValue);
}

void MySPI_Init(void){

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Pin = NSS_Pin | SCK_Pin | MISO_Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	GPIO_SetBits(GPIOB,NSS_Pin | MISO_Pin);
	GPIO_ResetBits(GPIOB,SCK_Pin);
}

void MySPI_Start(void){
	MySPI_W_NSS(0);
}

void MySPI_Stop(void){
	MySPI_W_NSS(1);
}

void MySPI_SendByte(uint8_t Byte){
	uint8_t i;
	for(i = 0;i < 8;i++){
		MySPI_W_MISO(Byte & (0x80 >> i));
		MySPI_W_SCK(1);
		MySPI_W_SCK(0);
	}
}


