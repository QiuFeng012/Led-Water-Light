#include "stm32f10x.h"                  // Device header
#include "MyI2C.h"
#include "MPU6050.h"
#include "Delay.h"

void MPU6050_WriteReg(uint8_t RegAddress,uint8_t Data){
	MyI2C_Start();
	MyI2C_SendByte(MPU6050_ADDRESS);
	MyI2C_ReceiveACK();
	MyI2C_SendByte(RegAddress);
	MyI2C_ReceiveACK();
	MyI2C_SendByte(Data);
	MyI2C_ReceiveACK();
	MyI2C_Stop();
}

uint8_t MPU6050_ReadReg(uint8_t RegAddress){
	uint8_t Data;
	
	MyI2C_Start();
	MyI2C_SendByte(MPU6050_ADDRESS);
	MyI2C_ReceiveACK();
	MyI2C_SendByte(RegAddress);
	MyI2C_ReceiveACK();
	
	MyI2C_Start();
	MyI2C_SendByte(MPU6050_ADDRESS | 0x01);
	MyI2C_ReceiveACK();
	Data = MyI2C_ReceiveByte();
	MyI2C_SendACK(1);
	MyI2C_Stop();
	
	return Data;
}

void MPU6050_Init(MPU6050_InitTypeDef* MPU6050_Initstruct){
	MyI2C_Init();
	MPU6050_WriteReg(MPU6050_PWR_MGMT_1,0x80);
	Delay_ms(100);
	MPU6050_WriteReg(MPU6050_PWR_MGMT_1,MPU6050_Initstruct->PWR_MGMT_1);
	MPU6050_WriteReg(MPU6050_PWR_MGMT_2,MPU6050_Initstruct->PWR_MGMT_2);
	MPU6050_WriteReg(MPU6050_CONFIG,MPU6050_Initstruct->CONFIG);
	MPU6050_WriteReg(MPU6050_SMPLRT_DIV,MPU6050_Initstruct->SMPLRT_DIV);
	MPU6050_WriteReg(MPU6050_GYRO_CONFIG,MPU6050_Initstruct->GYRO_CONFIG);
	MPU6050_WriteReg(MPU6050_ACCEL_CONFIG,MPU6050_Initstruct->ACCEL_CONFIG);
	
}

int16_t MPU6050_ReadData(uint8_t DataAddress){
	int16_t Data_H,Data_L;
	
	MyI2C_Start();
	MyI2C_SendByte(MPU6050_ADDRESS);
	MyI2C_ReceiveACK();
	MyI2C_SendByte(DataAddress);
	MyI2C_ReceiveACK();
	
	MyI2C_Start();
	MyI2C_SendByte(MPU6050_ADDRESS | 0x01);
	MyI2C_ReceiveACK();
	Data_H = MyI2C_ReceiveByte();
	MyI2C_SendACK(0);
	Data_L = MyI2C_ReceiveByte();
	MyI2C_SendACK(1);
	MyI2C_Stop();
	
	int16_t Data = (Data_H << 8) | Data_L;
	return Data;
}


