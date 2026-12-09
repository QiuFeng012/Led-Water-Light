#ifndef _MySPI_H
#define _MySPI_H

#define NSS_Pin				GPIO_Pin_12
#define SCK_Pin				GPIO_Pin_13
#define MISO_Pin			GPIO_Pin_14

void MySPI_Init(void);
void MySPI_Start(void);
void MySPI_Stop(void);
void MySPI_SendByte(uint8_t Byte);

#endif
