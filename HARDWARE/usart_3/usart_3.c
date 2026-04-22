#include "usart_3.h"

/*********1号定义*********
uint8_t uasrt_3_RxData;//接收到的数据变量
uint8_t uasrt_3_RxFlag;//接收到的标志位变量
*/

//**********2号定义*********
//uint8_t uasrt_3_TxPacket[4];//定义发送数据包数组，数据包格式：FF 01 02 03 04 FE
uint8_t uasrt_3_TxPacket[] = {0x01, 0x02, 0x03, 0x04}; // 定义发送数据包数组
uint8_t uasrt_3_RxPacket[1];//定义接收数据包数组
uint8_t uasrt_3_RxFlag;	//定义接收数据包标志位


/**********3号定义*********
char uasrt_3_RxPacket[100];	//定义接收数据包数组，数据包格式"@MSG\r\n"
uint8_t uasrt_3_RxFlag;			//定义接收数据包标志位
*/

void uasrt_3_Init(u32 bound_3)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;//TX
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;//RX
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = bound_3;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART3, &USART_InitStructure);
	
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_Cmd(USART3, ENABLE);
}

//发送一个字节
void uasrt_3_SendByte(uint8_t Byte)
{
	USART_SendData(USART3, Byte);
	while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
}

//发送一个数组
void uasrt_3_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)
	{
		uasrt_3_SendByte(Array[i]);
	}
}

//发送一个字符串
void uasrt_3_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)
	{
		uasrt_3_SendByte(String[i]);
	}
}

//次方函数（内部使用---计算的结果先赋值给一个变量——再用prinyf()打印即可）
//uint32_t result = uasrt_3_Pow(2, 3);		 uasrt_3_Printf("2^3 = %d\n", result);
uint32_t uasrt_3_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y --)
	{
		Result *= X;
	}
	return Result;
}

//发送一个数字
void uasrt_3_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)
	{
		uasrt_3_SendByte(Number / uasrt_3_Pow(10, Length - i - 1) % 10 + '0');
	}
}

//重定向c库函数printf到串口
int fputc(int ch, FILE *f)
{
	uasrt_3_SendByte(ch);
	return ch;
}

//串口printf函数
void uasrt_3_Printf(char *format, ...)
{
	char String[100];
	va_list arg;
	va_start(arg, format);
	vsprintf(String, format, arg);
	va_end(arg);
	uasrt_3_SendString(String);
}



/***********************************1号——串口接送一个字符或一个数字*************************************************
//获取串口接收标志
uint8_t uasrt_3_GetRxFlag(void)
{
	if (uasrt_3_RxFlag == 1)
	{
		uasrt_3_RxFlag = 0;
		return 1;
	}
	return 0;
}
//获取串口接收数据
uint8_t uasrt_3_GetRxData(void)
{
	return uasrt_3_RxData;
}

//串口3中断服务函数
 void USART3_IRQHandler(void)
 {
 	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
 	{
 		uasrt_3_RxData = USART_ReceiveData(USART3);
 		uasrt_3_RxFlag = 1;
 		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
 	}
}
*/



//*************************2号--串口发送或接收HEX数据包***********************************************
void uasrt_3_SendPacket(void)//发送数据包
{
	uasrt_3_SendByte(0xFF);//包头
	uasrt_3_SendArray(uasrt_3_TxPacket, 1);//数据
	uasrt_3_SendByte(0xFE);//包尾
}

uint8_t uasrt_3_GetRxFlag(void)//获取接收标志位
{
	if (uasrt_3_RxFlag == 1)			//如果标志位为1
	{
		uasrt_3_RxFlag = 0;
		return 1;					//则返回1，并自动清零标志位
	}
	return 0;						//如果标志位为0，则返回0
}

//串口3中断服务函数
void USART3_IRQHandler(void)
{
	static uint8_t RxState = 0;		//当前状态机状态的静态变量
	static uint8_t pRxPacket = 0;	//当前接收数据位置的静态变量
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{
		uint8_t RxData = USART_ReceiveData(USART3);
		
		//使用状态机的思路，依次处理数据包的不同部分
		
		//当前状态为0，接收数据包包头
		if (RxState == 0)
		{
			if (RxData == 0xFF)			//包头
			{
				RxState = 1;			//置下一个状态
				pRxPacket = 0;		//数据包的位置归零
			}
		}
		//当前状态为1，接收数据包数据
		else if (RxState == 1)
		{
			uasrt_3_RxPacket[pRxPacket] = RxData;	//将数据存入数据包数组的指定位置
			pRxPacket ++;				//数据包的位置自增
			if (pRxPacket >= 1)			//如果收够4个数据!!!!!!!!!!!!!!!!!!!!!!!!!!******
			{
				RxState = 2;			//置下一个状态
			}
		}
		//当前状态为2，接收数据包包尾
		else if (RxState == 2)
		{
			if (RxData == 0xFE)			//包尾
			{
				RxState = 0;			//状态归0
				uasrt_3_RxFlag = 1;		//接收数据包标志位置1，成功接收一个数据包
			}
		}
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);		//清除标志位
	}
}


/************************3号--串口发送或接收文本数据包*********************************
void USART3_IRQHandler(void)
{
	static uint8_t RxState = 0;		//定义表示当前状态机状态的静态变量
	static uint8_t pRxPacket = 0;	//定义表示当前接收数据位置的静态变量
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{
		uint8_t RxData = USART_ReceiveData(USART3);
		//使用状态机的思路，依次处理数据包的不同部分
		//当前状态为0，接收数据包包头
		if (RxState == 0)
		{
			if (RxData == '@' && uasrt_3_RxFlag == 0)		//如果数据确实是包头，并且上一个数据包已处理完毕
			{
				RxState = 1;			//置下一个状态
				pRxPacket = 0;			//数据包的位置归零
			}
		}
		//当前状态为1，接收数据包数据，同时判断是否接收到了第一个包尾
		else if (RxState == 1)
		{
			if (RxData == '\r')			//如果收到第一个包尾
			{
				RxState = 2;			//置下一个状态
			}
			else						//接收到了正常的数据
			{
				uasrt_3_RxPacket[pRxPacket] = RxData;		//将数据存入数据包数组的指定位置
				pRxPacket ++;			//数据包的位置自增
			}
		}
		//当前状态为2，接收数据包第二个包尾
		else if (RxState == 2)
		{
			if (RxData == '\n')			//如果收到第二个包尾
			{
				RxState = 0;			//状态归0
				uasrt_3_RxPacket[pRxPacket] = '\0';			//将收到的字符数据包添加一个字符串结束标志
				uasrt_3_RxFlag = 1;		//接收数据包标志位置1，成功接收一个数据包
			}
		}
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);		//清除标志位
	}
}
*/

/*
//串口3中断服务函数
void USART3_IRQHandler(void)
{
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{
		uint8_t RxData = USART_ReceiveData(USART3);
		

		USART_ClearITPendingBit(USART3, USART_IT_RXNE);//清除标志位
	}
}
*/	
