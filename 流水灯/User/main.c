#include "stm32f10x.h"                  // Device header
#include "MPU6050.h"
#include "OLED.h"		/**此文件由 “江协” 获得**/
#include "Delay.h"
#include "MAX7219.h"

#define TILT_DIV    2048    /* 灵敏度：8192=90°才到边，2048≈45°到边，越小越灵敏 */
#define DEAD_ZONE   350     /* 静止死区，抑制抖动（约 2° ） */

int16_t ACCEL_X,ACCEL_Y,ACCEL_Z;
int16_t ACCEL_X_f,ACCEL_Y_f;
int16_t TEMP;
int16_t GYRO_X,GYRO_Y,GYRO_Z;
/**此部分由AI生成 START**/
int8_t x,y;
uint8_t i;
uint8_t frame[8];
/**此部分由AI生成 END**/

int main(void){
	
	
	OLED_Init();
	MAX7219_Init();
	
	MPU6050_InitTypeDef MPU6050_Initstructure;
	MPU6050_Initstructure.CONFIG = 0x03;
	MPU6050_Initstructure.ACCEL_CONFIG = 0x08;
	MPU6050_Initstructure.GYRO_CONFIG = 0x08;
	MPU6050_Initstructure.PWR_MGMT_1 = 0x01;
	MPU6050_Initstructure.PWR_MGMT_2 = 0x00;
	MPU6050_Initstructure.SMPLRT_DIV = 0x09;
	MPU6050_Init(&MPU6050_Initstructure);
	
	while (1){
		
		ACCEL_X = MPU6050_ReadData(MPU6050_ACCEL_X);
		ACCEL_Y = MPU6050_ReadData(MPU6050_ACCEL_Y);
		ACCEL_Z = MPU6050_ReadData(MPU6050_ACCEL_Z);
		GYRO_X = MPU6050_ReadData(MPU6050_GYRO_X);
		GYRO_Y = MPU6050_ReadData(MPU6050_GYRO_Y);
		GYRO_Z = MPU6050_ReadData(MPU6050_GYRO_Z);
		
		/**此部分由AI生成 START**/
		/* 一阶低通：新值占 1/4，抗手抖和电机振动 */
		ACCEL_X_f = (ACCEL_X_f * 3 + ACCEL_X) / 4;
		ACCEL_Y_f = (ACCEL_Y_f * 3 + ACCEL_Y) / 4;

		/* 映射到 0~7；ax 取反号是为了“球往低处滚”，方向不对就改这一行的符号 */
		x = 4 - ACCEL_X_f / TILT_DIV;
		y = 4 + ACCEL_Y_f / TILT_DIV;
		
		/* 死区：接近水平时锁在中间，否则会抖成一片 */
		if (ACCEL_X_f > -DEAD_ZONE && ACCEL_X_f < DEAD_ZONE) x = 4;
		if (ACCEL_Y_f > -DEAD_ZONE && ACCEL_Y_f < DEAD_ZONE) y = 4;
		
		/* 钳位，防止 tilt 超过 90° 时越界写崩数组 */
		if (x < 0) x = 0;
		if (x > 7) x = 7;
		if (y < 0) y = 0;
		if (y > 7) y = 7;
		
		/**此部分由AI生成 END**/
		
		MAX7219_Led_On(x,y);
		
		/**此部分由AI生成 START**/
		Delay_ms(20);          /* 50Hz，手感刚好 */
		/**此部分由AI生成 END**/
		
		OLED_ShowSignedNum(1,1,ACCEL_X,6);
		OLED_ShowSignedNum(2,1,ACCEL_Y,6);
		OLED_ShowSignedNum(3,1,ACCEL_Z,6);
		OLED_ShowSignedNum(1,9,GYRO_X,6);
		OLED_ShowSignedNum(2,9,GYRO_Y,6);
		OLED_ShowSignedNum(3,9,GYRO_X,6);
		
	}
}
