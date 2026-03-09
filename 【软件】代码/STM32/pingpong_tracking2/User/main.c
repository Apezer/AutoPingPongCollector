#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "OLED.h"
#include "stdio.h"
#include "Motor.h"
#include "Control.h"
#include "Serial.h"
#include "Servo.h"

#define BUFFER_SIZE 32

char rx_buffer[BUFFER_SIZE]; // 接收缓冲区
uint8_t rx_index = 0, RxState = 0;        // 当前接收数据的索引
uint8_t State;

#define Finding_ball 0
#define Tracking_ball 1
#define Picking_ball 2

int main(void)
{	
	char text[20];
	int Angle = 165;
	speed_x = 0;
	
	LED_Init();
	OLED_Init();	
	Motor_Init(6, 1000);
	Servo_Init();
	Servo1_SetAngle(165);	
	Servo2_SetAngle(15);
	Serial1_Init(115200);
	Delay_ms(3000);
	while (1)
	{		
		sprintf(text, "DX:%d  ", DX);
		OLED_ShowString(1, 1, text);
		sprintf(text, "DY:%d  ", DY);
		OLED_ShowString(2, 1, text);		
		OLED_Refresh();	
		
		if(DX == 360)
		{
			State = Finding_ball;
		}
		else if(DX >= -35 && DX <= 35 && DY >= 12 && DY <= 28)
		{
			State = Picking_ball;
		}
		else 
		{
			State = Tracking_ball;
		}
		
		if(State == Finding_ball)
		{
			speed_y = 0;
			speed_z = 1200;
		}
		else if(State == Tracking_ball)
		{
			speed_y = -22 * (DY - 20);
			speed_z = 22 * DX;				
		}
		else if(State == Picking_ball)
		{
			speed_y = 0;
			speed_z = 0;
			Kinematic_Analysis(speed_x, speed_y, speed_z);
			motor_control();	
			for(Angle = 165; Angle > 10; Angle--)
			{
				Servo1_SetAngle(Angle);	
				Servo2_SetAngle(180 -Angle);	
				Delay_ms(10);
			}
			for(Angle = 10; Angle < 165; Angle++)
			{
				Servo1_SetAngle(Angle);	
				Servo2_SetAngle(180 -Angle);	
				Delay_ms(10);
			}	
		}
		Kinematic_Analysis(speed_x, speed_y, speed_z);
		motor_control();	
	}
}

void USART1_IRQHandler(void)
{
	if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)		//判断是否是USART1的接收事件触发的中断
	{
		char received_byte = USART_ReceiveData(USART1);  // 读取接收到的数据

		if(RxState == 0)
		{
			if (received_byte == '\r')
			{
				RxState = 1;
			}
			else
			{
				// 将接收到的字节存入缓冲区
				rx_buffer[rx_index++] = received_byte;
			}		
		}
		else if(RxState == 1)
		{
			if (received_byte == '\n')
			{				
				rx_buffer[rx_index] = '\0';  // 末尾添加结束符
				rx_index = 0;  // 重置索引，准备接收下一条数据
				RxState = 0;
				sscanf(rx_buffer, "DX:%d,DY:%d", &DX, &DY); 				    // 解析角度值
			}
		}
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);			//清除USART1的RXNE标志位
	}
}

