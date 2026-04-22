#ifndef __KEY_H
#define __KEY_H

#include "sys.h"
#include "Delay.h"

#define KEY1 PCin(14)
#define KEY2 PAin(12)	
#define KEY3 PAin(15)

void Key_Init(void);
uint8_t Key_GetNum(void);
void Key_Tick(void);

#endif
