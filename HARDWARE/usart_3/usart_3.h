#ifndef __USART_3_H
#define __USART_3_H

#include <stdio.h>//标准库
#include <stdarg.h>
#include "stm32f10x.h"                  // Device header

/******3号声明******
extern char uasrt_3_RxPacket[];	//接收到的数据变量
extern uint8_t uasrt_3_RxFlag;   //接收到的标志位变量
*/

//******2号声明*******
extern uint8_t uasrt_3_TxPacket[];//定义发送数据包数组，数据包格式：FF 01 02 03 04 FE
extern uint8_t uasrt_3_RxPacket[];//定义接收数据包数组

void uasrt_3_Init(u32 bound_3);
void uasrt_3_SendByte(uint8_t Byte);//发送一个字节数据。
void uasrt_3_SendArray(uint8_t *Array, uint16_t Length);//发送一个数组。
void uasrt_3_SendString(char *String);//发送一个字符串。
void uasrt_3_SendNumber(uint32_t Number, uint8_t Length);//发送一个数字。
void uasrt_3_Printf(char *format, ...);

/*******1号声明*****
uint8_t uasrt_3_GetRxFlag(void);//获取接收标志位。
uint8_t uasrt_3_GetRxData(void);//获取接收到的数据。
*/

//******2号声明*****
void uasrt_3_SendPacket(void);//发送数据包 
uint8_t uasrt_3_GetRxFlag(void);//获取接收标志位


#endif
