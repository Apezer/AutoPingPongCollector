#ifndef __LED_H
#define __LED_H

void LED_Init(void);
void LED_ON(void);
void LED_OFF(void);
void LED_Toggle(void);
void Breathing_LED_Init(void);
void LED_PWM_SetCompare1(uint16_t Compare);

#endif
