#ifndef _Led_H
#define _Led_H

extern uint16_t Led_Pin[5];


void Led_Init(void);
void Led_Breath(void);
void Led_Goal_On(void);
void Led_Goal_Off(void);
void Ledx_Turn_On(uint8_t Num);
void Ledx_Turn_Off(uint8_t Num);

#endif
