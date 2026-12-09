#ifndef _MAX7219_H
#define _MAX7219_H

/*¼Ä´æÆ÷µØÖ·*/

#define MAX7219_Digit_0				0x01
#define MAX7219_Digit_1				0x02
#define MAX7219_Digit_2				0x03
#define MAX7219_Digit_3				0x04
#define MAX7219_Digit_4				0x05
#define MAX7219_Digit_5				0x06
#define MAX7219_Digit_6				0x07
#define MAX7219_Digit_7				0x08
#define MAX7219_Decode_Mode			0x09
#define MAX7219_Intensity			0x0A
#define MAX7219_Scan_Limit			0x0B
#define MAX7219_Shutdown			0x0C

#define MAX7219_Display_Test		0x0F

void MAX7219_Init(void);
void MAX7219_Led_On(uint8_t x,uint8_t y);
#endif
