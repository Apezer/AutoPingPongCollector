#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "Control.h"


#define a_PARAMETER (0.2f)
#define b_PARAMETER (0.18f)

#define abs(x) ((x) > 0 ? (x) : -(x))

int angle_value = 0;
float speed_y, speed_x, speed_z;


int16_t Motor1_Target_speed, Motor2_Target_speed, Motor3_Target_speed, Motor4_Target_speed;
int16_t Motor3_Actual_speed, Motor4_Actual_speed;
int16_t Motor1_speed, Motor2_speed, Motor3_speed, Motor4_speed;
int32_t Motor1_Target_position, Motor2_Target_position, Motor3_Target_position, Motor4_Target_position;
int32_t Motor1_Actual_position, Motor2_Actual_position, Motor3_Actual_position, Motor4_Actual_position;


void motor_control(void)
{
	Motor1_SetSpeed(Motor1_Target_speed);
	Motor2_SetSpeed(Motor2_Target_speed);
	Motor3_SetSpeed(Motor3_Target_speed);
	Motor4_SetSpeed(Motor4_Target_speed);
}

void Kinematic_Analysis(float Vx, float Vy, float Vz)
{
	Motor1_Target_speed = Vy + Vx + Vz * (a_PARAMETER + b_PARAMETER);
	Motor2_Target_speed = Vy - Vx - Vz * (a_PARAMETER + b_PARAMETER);
	Motor3_Target_speed = Vy - Vx + Vz * (a_PARAMETER + b_PARAMETER);
	Motor4_Target_speed = Vy + Vx - Vz * (a_PARAMETER + b_PARAMETER);
}


void Clear_Encoder(void)
{
	Motor1_Actual_position = 0;
	Motor2_Actual_position = 0;
	Motor3_Actual_position = 0;
	Motor4_Actual_position = 0;
}

