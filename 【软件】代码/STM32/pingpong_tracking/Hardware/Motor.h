#ifndef __MOTOR_H__
#define __MOTOR_H__

void Motor_Init(uint16_t Psc,uint16_t Per);

void Motor1_SetSpeed(int16_t Speed);
void Motor2_SetSpeed(int16_t Speed);
void Motor3_SetSpeed(int16_t Speed);
void Motor4_SetSpeed(int16_t Speed);

#endif
