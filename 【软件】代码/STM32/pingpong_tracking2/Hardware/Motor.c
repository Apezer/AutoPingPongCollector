#include "stm32f10x.h"                  // Device header

/*DRV8833电机驱动*/
#define Motor_Mode    2			//电机驱动模式设置，1为滑动（快速衰减），2为制动（慢速衰减）

int16_t Duty_Max;

void Motor_Init(uint16_t Psc,uint16_t Per)
{
	Duty_Max = Per;
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1 | RCC_APB2Periph_TIM8 | RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;				//将引脚初始化为复用推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;				//将引脚初始化为复用推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = Per - 1;		    //ARR 自动重装载值
	TIM_TimeBaseInitStructure.TIM_Prescaler = Psc - 1;			//PSC 预分频器
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);
	TIM_TimeBaseInit(TIM8, &TIM_TimeBaseInitStructure);
	
	/*输出比较初始化*/ 
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;				//PWM模式1，定时器计数小于 TIM_Pulse时，输出有效电平
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;		//CCR 初始值
	TIM_OC1Init(TIM2, &TIM_OCInitStructure);						//TIM2定时器通道1使能
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);						//TIM2定时器通道2使能
	TIM_OC3Init(TIM2, &TIM_OCInitStructure);						//TIM2定时器通道3使能
	TIM_OC4Init(TIM2, &TIM_OCInitStructure);						//TIM2定时器通道4使能
	TIM_OC1Init(TIM3, &TIM_OCInitStructure);						//TIM3定时器通道1使能
	TIM_OC2Init(TIM3, &TIM_OCInitStructure);						//TIM3定时器通道2使能
	TIM_OC3Init(TIM3, &TIM_OCInitStructure);						//TIM3定时器通道3使能
	TIM_OC4Init(TIM3, &TIM_OCInitStructure);						//TIM3定时器通道4使能
	
	/*TIM使能*/
	TIM_Cmd(TIM2, ENABLE);	
	TIM_Cmd(TIM3, ENABLE);
//	TIM_CtrlPWMOutputs(TIM8, ENABLE);			//高级定时器专属	
//	TIM_CtrlPWMOutputs(TIM1, ENABLE);			//高级定时器专属
}
/**
  * 函    数：设置电机速度
  * 参    数：Speed - 要设置的电机速度，正值表示前进，负值表示后退
  * 功能描述：
  *   根据电机工作模式调整PWM占空比，以控制电机速度。
  *   在滑动模式下，占空比越大，电机转速越快。
  *   在制动模式下，占空比越小，电机转速越快。
  * 返 回 值：无
  */
void Motor1_SetSpeed(int16_t Speed)
{
	int16_t compare1 = 0, compare2 = 0;

	Speed = (Speed > Duty_Max) ? Duty_Max : (Speed < -Duty_Max) ? -Duty_Max : Speed;
    if (Motor_Mode == 1) // 滑动模式
    {
        compare1 = (Speed >= 0) ? Speed : 0;
        compare2 = (Speed >= 0) ? 0 : -Speed;
    }
    else if (Motor_Mode == 2) // 制动模式
    {
        compare1 = (Speed >= 0) ? Duty_Max : Duty_Max + Speed;
        compare2 = (Speed >= 0) ? Duty_Max - Speed : Duty_Max;
    }

    TIM_SetCompare1(TIM2, compare2);
    TIM_SetCompare2(TIM2, compare1);
}

void Motor2_SetSpeed(int16_t Speed)
{
	int16_t compare1 = 0, compare2 = 0;

	Speed = (Speed > Duty_Max) ? Duty_Max : (Speed < -Duty_Max) ? -Duty_Max : Speed;	
    if (Motor_Mode == 1) // 滑动模式
    {
        compare1 = (Speed >= 0) ? Speed : 0;
        compare2 = (Speed >= 0) ? 0 : -Speed;
    }
    else if (Motor_Mode == 2) // 制动模式
    {
        compare1 = (Speed >= 0) ? Duty_Max : Duty_Max + Speed;
        compare2 = (Speed >= 0) ? Duty_Max - Speed : Duty_Max;
    }

    TIM_SetCompare3(TIM2, compare1);
    TIM_SetCompare4(TIM2, compare2);
}

void Motor3_SetSpeed(int16_t Speed)
{
	int16_t compare1 = 0, compare2 = 0;
	
	Speed = (Speed > Duty_Max) ? Duty_Max : (Speed < -Duty_Max) ? -Duty_Max : Speed;
    if (Motor_Mode == 1) // 滑动模式
    {
        compare1 = (Speed >= 0) ? Speed : 0;
        compare2 = (Speed >= 0) ? 0 : -Speed;
    }
    else if (Motor_Mode == 2) // 制动模式
    {
        compare1 = (Speed >= 0) ? Duty_Max : Duty_Max + Speed;
        compare2 = (Speed >= 0) ? Duty_Max - Speed : Duty_Max;
    }

    TIM_SetCompare1(TIM3, compare2);
    TIM_SetCompare2(TIM3, compare1);
}

void Motor4_SetSpeed(int16_t Speed)
{
	int16_t compare1 = 0, compare2 = 0;

	Speed = (Speed > Duty_Max) ? Duty_Max : (Speed < -Duty_Max) ? -Duty_Max : Speed;
    if (Motor_Mode == 1) // 滑动模式
    {
        compare1 = (Speed >= 0) ? Speed : 0;
        compare2 = (Speed >= 0) ? 0 : -Speed;
    }
    else if (Motor_Mode == 2) // 制动模式
    {
        compare1 = (Speed >= 0) ? Duty_Max : Duty_Max + Speed;
        compare2 = (Speed >= 0) ? Duty_Max - Speed : Duty_Max;
    }

    TIM_SetCompare3(TIM3, compare1);
    TIM_SetCompare4(TIM3, compare2);
}
