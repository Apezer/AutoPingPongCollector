#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "OLED.h"
#include "stdio.h"
#include "Motor.h"
#include "Control.h"
#include "Serial.h"

#define BUFFER_SIZE 32

char rx_buffer[BUFFER_SIZE]; // 接收缓冲区
uint8_t rx_index = 0, RxState = 0;        // 当前接收数据的索引

int main(void)
{	
	char text[20];
	
	LED_Init();
	OLED_Init();	
	Motor_Init(6, 1000);
	Serial1_Init(115200);
	while (1)
	{
		sprintf(text, "DX:%d  ", angle_value);
		OLED_ShowString(1,1,text);
		OLED_Refresh();	
		speed_x = 0;
		if(angle_value == 360)
		{
			speed_y = 0;
			speed_z = 1250;
		}
		else 
		{
			speed_y = 500;
			speed_z = 6 * angle_value;			
		}
		Kinematic_Analysis(speed_x, speed_y, speed_z);
		motor_control();		
	}
}

void TIM6_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
		static uint16_t count = 0;
		count++;
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update);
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
				sscanf(rx_buffer, "DX:%d", &angle_value); 				    // 解析角度值
			}
		}
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);			//清除USART1的RXNE标志位
	}
}

