#ifndef __CONTROL_H__
#define __CONTROL_H__

typedef enum {
	Turn_NULL,
    Turn90,
	Turn_90,
    Turn180       
} turn_flag;


extern float speed_y, speed_x, speed_z;
extern int angle_value;

extern int16_t Motor1_Target_speed, Motor2_Target_speed, Motor3_Target_speed, Motor4_Target_speed;
extern int16_t Motor1_Actual_speed, Motor2_Actual_speed, Motor3_Actual_speed, Motor4_Actual_speed;
extern int16_t Motor1_speed, Motor2_speed, Motor3_speed, Motor4_speed;
extern int32_t Motor1_Target_position, Motor2_Target_position, Motor3_Target_position, Motor4_Target_position;
extern int32_t Motor1_Actual_position, Motor2_Actual_position, Motor3_Actual_position, Motor4_Actual_position;


void motor_control(void);
void Kinematic_Analysis(float Vx, float Vy, float Vz);
void motor_off(void);
void Clear_Encoder(void);

#endif
