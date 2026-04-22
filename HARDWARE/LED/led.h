#ifndef __LED_H
#define __LED_H

#include "sys.h" 

//LED端口定义
#define LED0 PCout(13)
#define LED1 PBout(8)	 
#define LED2 PBout(9)
#define Buzz PAout(4)	

void LED_Init(void);
void Buzzer_Init(void);

#endif
