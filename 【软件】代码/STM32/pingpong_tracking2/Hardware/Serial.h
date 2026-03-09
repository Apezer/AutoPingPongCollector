#ifndef __SERIAL_H__
#define __SERIAL_H__

#include <stdio.h>

void Serial1_Init(uint32_t BaudRate);
void Serial1_SendByte(uint8_t Byte);
void Serial1_SendArray(uint8_t *Array, uint16_t Length);
void Serial1_SendString(char *String);
void Serial1_Printf(char *format, ...);
uint8_t Serial1_GetRxFlag(void);
uint8_t Serial1_GetRxData(void);

void Serial3_Init(uint32_t BaudRate);
void Serial3_SendByte(uint8_t Byte);
void Serial3_SendString(char *String);
void Serial3_Printf(char *format, ...);

#endif
