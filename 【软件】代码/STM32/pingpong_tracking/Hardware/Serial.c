#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>

uint8_t Serial1_RxData;		//定义串口接收的数据变量
uint8_t Serial1_RxFlag;		//定义串口接收的标志位变量
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口1初始化函数
// 参数说明     BaudRate    设置串口1的波特率
// 返回参数     void
// 使用示例     Serial1_Init(9600); // 初始化串口1，波特率为9600
// 备注信息     此函数用于配置并初始化串口1的参数。包括波特率、数据位、停止位、无奇偶校验等标准串口通信设置。
//              同时还初始化了GPIOA的引脚9为复用推挽输出，用于串口1的发送端 (Tx)。
//-------------------------------------------------------------------------------------------------------------------
void Serial1_Init(uint32_t BaudRate)
{
    // 使能串口1和GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;          
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;                 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;       		// 配置GPIOA引脚9为复用推挽输出
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;				//将PA10引脚初始化为上拉输入
	GPIO_Init(GPIOA, &GPIO_InitStructure);					
    
    /*配置USART1串口参数*/
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = BaudRate;            							  // 设置波特率
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;  	  // 无硬件流控制
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;         			  // 串口模式为发送模式和接收
    USART_InitStructure.USART_Parity = USART_Parity_No;     							  // 无奇偶校验
    USART_InitStructure.USART_StopBits = USART_StopBits_1;   							  // 1个停止位
    USART_InitStructure.USART_WordLength = USART_WordLength_8b; 						  // 字长为8位
    USART_Init(USART1, &USART_InitStructure);
	
	/*中断输出配置*/
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);			//开启串口接收数据的中断
	
	/*NVIC中断分组*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);			//配置NVIC为分组2
	
	/*NVIC配置*/
	NVIC_InitTypeDef NVIC_InitStructure;							//定义结构体变量
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;				//选择配置NVIC的USART1线
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;					//指定NVIC线路使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;		//指定NVIC线路的抢占优先级为1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;				//指定NVIC线路的响应优先级为1
	NVIC_Init(&NVIC_InitStructure);									//将结构体变量交给NVIC_Init，配置NVIC外设
   
    /*使能串口1*/
    USART_Cmd(USART1, ENABLE);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口1发送单字节数据
// 参数说明     Byte        要发送的字节数据
// 返回参数     void
// 使用示例     Serial1_SendByte(0x55); // 通过串口1发送0x55字节
// 备注信息     此函数用于通过串口1发送一个字节的数据。函数首先调用USART_SendData将数据加载到发送寄存器
//-------------------------------------------------------------------------------------------------------------------
void Serial1_SendByte(uint8_t Byte)
{
    // 将数据加载到串口1的数据寄存器
    USART_SendData(USART1, Byte);
    
    // 等待发送完成标志 (TXE) 置位，表示数据已成功发送
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

void Serial1_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial1_SendByte(Array[i]);
	}
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口1发送字符串
// 参数说明     String      要发送的字符串，以'\0'结尾
// 返回参数     void
// 使用示例     Serial1_SendString("Hello, World!"); // 通过串口1发送 "Hello, World!"
// 备注信息     此函数逐字节通过串口1发送一个以空字符结尾的字符串。它通过循环遍历字符串的每一个
//              字符并调用 Serial1_SendByte 发送该字符，直到遇到字符串的结尾标志 '\0'。
//-------------------------------------------------------------------------------------------------------------------
void Serial1_SendString(char *String)
{
    uint8_t i;
    
    // 遍历字符串的每一个字符，直到遇到字符串结尾标志 '\0'
    for (i = 0; String[i] != '\0'; i++)
    {
        // 逐字节发送字符串
        Serial1_SendByte(String[i]);
    }
}

//printf重定向到串口1
int fputc(int ch, FILE *f)
{
	Serial1_SendByte(ch);
	return ch;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口1格式化输出函数
// 参数说明     format      格式化字符串，类似于printf的使用方式
//              ...         变长参数，用于提供格式化字符串中的变量
// 返回参数     void
// 使用示例     Serial1_Printf("Value: %d\n", 100); // 通过串口1输出 "Value: 100"
// 备注信息     此函数通过串口1发送格式化字符串。函数内部使用vsprintf将格式化字符串和变长参数
//              处理后转换为实际的字符串，然后调用Serial1_SendString进行发送。
//-------------------------------------------------------------------------------------------------------------------
void Serial1_Printf(char *format, ...)
{
    char String[100];                  // 临时字符串缓冲区，用于存储格式化后的字符串
    va_list arg;                       // 定义变长参数列表
    va_start(arg, format);             // 初始化变长参数列表
    vsprintf(String, format, arg);     // 格式化字符串并将结果存入String
    va_end(arg);                       // 结束变长参数处理
    Serial1_SendString(String);        // 通过串口1发送格式化后的字符串
}

uint8_t Serial1_GetRxFlag(void)
{
	if (Serial1_RxFlag == 1)			//如果标志位为1
	{
		Serial1_RxFlag = 0;
		return 1;					//则返回1，并自动清零标志位
	}
	return 0;						//如果标志位为0，则返回0
}

uint8_t Serial1_GetRxData(void)
{
	return Serial1_RxData;			//返回接收的数据变量
}

/*************************************以下为串口3的配置函数*************************************************/
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口3初始化函数
// 参数说明     BaudRate    设置串口3的波特率
// 返回参数     void
// 使用示例     Serial1_Init(9600); // 初始化串口3，波特率为9600
// 备注信息     此函数用于配置并初始化串口3的参数。包括波特率、数据位、停止位、无奇偶校验等标准串口通信设置。
//-------------------------------------------------------------------------------------------------------------------
void Serial3_Init(uint32_t BaudRate)
{
	/*使能串口3和GPIOB时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	 /*配置USART3串口初始化*/
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = BaudRate;										//设置波特率
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;		//无硬件流控制
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;						// 串口模式为发送模式和接收
	USART_InitStructure.USART_Parity = USART_Parity_No;									// 无奇偶校验
	USART_InitStructure.USART_StopBits = USART_StopBits_1;								// 1个停止位
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;							// 字长为8位
	USART_Init(USART3, &USART_InitStructure);
	
	USART_Cmd(USART3, ENABLE);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口3发送单字节数据
// 参数说明     Byte        要发送的字节数据
// 返回参数     void
// 使用示例     Serial3_SendByte(0x55); // 通过串口1发送0x55字节
// 备注信息     此函数用于通过串口3发送一个字节的数据。函数首先调用USART_SendData将数据加载到发送寄存器
//-------------------------------------------------------------------------------------------------------------------
void Serial3_SendByte(uint8_t Byte)
{
	USART_SendData(USART3, Byte);
	while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口3发送字符串
// 参数说明     String      要发送的字符串，以'\0'结尾
// 返回参数     void
// 使用示例     Serial3_SendString("Hello, World!"); // 通过串口3发送 "Hello, World!"
// 备注信息     此函数逐字节通过串口1发送一个以空字符结尾的字符串。它通过循环遍历字符串的每一个
//              字符并调用 Serial3_SendByte 发送该字符，直到遇到字符串的结尾标志 '\0'。
//-------------------------------------------------------------------------------------------------------------------
void Serial3_SendString(char *String)
{
    uint8_t i;
    
    // 遍历字符串的每一个字符，直到遇到字符串结尾标志 '\0'
    for (i = 0; String[i] != '\0'; i++)
    {
        // 逐字节发送字符串
        Serial3_SendByte(String[i]);
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     串口3格式化输出函数
// 参数说明     format      格式化字符串，类似于printf的使用方式
//              ...         变长参数，用于提供格式化字符串中的变量
// 返回参数     void
// 使用示例     Serial3_Printf("Value: %d\n", 100); // 通过串口1输出 "Value: 100"
// 备注信息     此函数通过串口1发送格式化字符串。函数内部使用vsprintf将格式化字符串和变长参数
//-------------------------------------------------------------------------------------------------------------------
void Serial3_Printf(char *format, ...)
{
    char String[100];                  // 临时字符串缓冲区，用于存储格式化后的字符串
    va_list arg;                       // 定义变长参数列表
    va_start(arg, format);             // 初始化变长参数列表
    vsprintf(String, format, arg);     // 格式化字符串并将结果存入String
    va_end(arg);                       // 结束变长参数处理
    Serial3_SendString(String);        // 通过串口3发送格式化后的字符串
}
