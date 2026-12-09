#include "stm32f10x.h"                  // Device header
#include "MAX7219.h"
#include "MySPI.h"

void MAX7219_WriteReg(uint8_t RegAddress,uint8_t Data){
	MySPI_Start();
	MySPI_SendByte(RegAddress);
	MySPI_SendByte(Data);
	MySPI_Stop();
}

void MAX7219_Init(void){
	MySPI_Init();
	
	MAX7219_WriteReg(MAX7219_Decode_Mode,0x00);
	MAX7219_WriteReg(MAX7219_Intensity,0x03);
	MAX7219_WriteReg(MAX7219_Scan_Limit,0x07);
	MAX7219_WriteReg(MAX7219_Shutdown,0x01);
	MAX7219_WriteReg(MAX7219_Display_Test,0x00);
	
	uint8_t x;
	for (x = 1;x <= 8;x++) MAX7219_WriteReg(x,0x00);
	
}

/**此部分由AI生成 START**/
void MAX7219_Led_On(uint8_t x,uint8_t y){
	uint8_t i;
	for (i = 0; i < 8; i++)				/* 8 行全写一遍，天然清屏 */
		MAX7219_WriteReg(0x01 + i, (i == y) ? (0x80 >> x) : 0x00);
}
/**此部分由AI生成 END**/

