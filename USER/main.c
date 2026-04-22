#include "Bsp.h"

volatile uint32_t time = 0;//时
volatile uint32_t minutes = 0;//分
volatile uint32_t sec = 0;//秒

/*****1号声明*****
uint8_t data;
*/

//*****2号声明*****
extern uint8_t uasrt_3_TxPacket[];

#define i 10//定义闹钟定时时间

volatile int mode;//选择模式标志位
volatile int f = i;//定义闹钟定时时间
volatile int y = 0;//置0标志位

#define BIT_0 (1 << 0) // 定义事件标志
#define BIT_1 (1 << 1) // 定义事件标志
#define BIT_2 (1 << 2) // 定义事件标志

	//软件定时器回调函数
void vTimerCallback(TimerHandle_t xTimer)
{
	// static int k;
	// k++;
	// OLED_Printf(0, 48, OLED_8X16, "timers: %d",k);
	// OLED_Update();
}

// 任务1_时钟_刷新OLED
void Task1(void *pvParameters)
{
	vTimerCallback(NULL);//软件定时器回调函数
	while(1)
   {	
		windowOLED("select", "1.pattern", "2.pattern");
		switch (mode)
		{
	 		case 1:
			do
			{
				OLED_Clear();
				OLED_Printf(0,0,OLED_8X16,"2025年2月12日");
				OLED_Printf(0,16,OLED_8X16,"%02d:%02d:%02d",time,minutes,sec);
				
				//OLED_Printf(0,32,OLED_8X16,"data:%c",data);//1号收

				//OLED_Printf(0,32,OLED_8X16,"%d,%d,%d,%d",uasrt_3_TxPacket[0],uasrt_3_TxPacket[1],uasrt_3_TxPacket[2],uasrt_3_TxPacket[3]);//2号发
				//OLED_Printf(0,32,OLED_8X16,"%d,%d,%d,%d",uasrt_3_RxPacket[0],uasrt_3_RxPacket[1],uasrt_3_RxPacket[2],uasrt_3_RxPacket[3]);//2号收
				OLED_Printf(0,32,OLED_8X16,"RX: %d",uasrt_3_RxPacket[0]);//2号收
				
				//OLED_Printf(0,32,OLED_8X16,"                      ");//清空,提前抢占指定区域，并清空，防止数据重叠
				//OLED_Printf(0,32,OLED_8X16,uasrt_3_RxPacket);		
				
				OLED_Update();
			} while (mode != 3);
			time = 0;
			minutes = 0;
			sec = 0;
			break;

			case 2:
			do
			{
				OLED_Clear();
				OLED_Printf(0,0,OLED_8X16,"f = %d",f);
				OLED_Update();
			} while (mode != 3);
			f = i;
			y = 0;//置0标志位,方便下次进入
			Buzz = 0;
			break;
		default:
			break;
		}
	}
}

// 任务2_闪灯
void Task2(void *pvParameters)
{	
    while(1)
    { 
		LED2 = 0;	
		vTaskDelay(pdMS_TO_TICKS(1000)); // 延时1秒
		LED2 = 1;
		vTaskDelay(pdMS_TO_TICKS(1000)); // 延时1秒
    }
}

// 任务3_按键扫描
void Task3(void *pvParameters)
{	
	uint8_t keyNum;

	while(1)
	{
		keyNum = Key_GetNum();
		if(keyNum == 1)
		{
			mode = 1;
		}
		
		if(keyNum == 2)
		{
			mode = 2;
		}
		
		if(keyNum == 3)
		{
			mode = 3;
		}
	}
}

// 任务4_串口收发一个字符或一个数字
void Task4(void *pvParameters)
{	
  while(1)
  { 
//发
//			uasrt_3_Printf("胡方圆12345ABCD\r\n");
//			vTaskDelay(pdMS_TO_TICKS(1000)); // 延时1秒

//收
/*    if (uasrt_3_GetRxFlag() == 1)// 检查是否有新的数据接收
    {
		data = uasrt_3_GetRxData();// 获取接收到的数据   
		uasrt_3_Printf("OK成功收到啦！");//接收提示
		switch (data)
			{
				case 'a':
					time += 1;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;
				break;

				case 'b':
					minutes += 1;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;
				break;

				case 'c':
					sec += 10;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;

				case 'd':
					f += 10;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;
				break;
				
				default:
					break;
			}
    }
*/
	}
}

// 任务5_串口收发HEX数据包
void Task5(void *pvParameters)
{	
    while(1)
    {
//发		
			//uasrt_3_SendPacket();//发送数据包
			//vTaskDelay(pdMS_TO_TICKS(1000)); // 延时1秒
//收
		if (uasrt_3_GetRxFlag() == 1)// 检查是否有新的数据接收
		{
			//发送格式:	FF 09 0A 0B 0C FE
			uasrt_3_Printf("U");//接收提示_55
			uint8_t j = uasrt_3_RxPacket[0];

			switch (uasrt_3_RxPacket[0])
			{
				case 1://0x01
					time += 1;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;
				break;

				case 2://0x02
					minutes += 1;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;
				break;

				case 3://0x03
					sec += 10;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;
				break;

				case 4://0x04
					f += 10;
					Buzz = 1;
					vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
					Buzz = 0;
				break;
				
				default:
					break;
			}
			if (j >=0x01 && j <= 0x64)//1-100
			{
				f = j;
				Buzz = 1;
				vTaskDelay(pdMS_TO_TICKS(100)); // 延时0.1秒
				Buzz = 0;
			}
		}
    }
}

// 任务6_串口收发文本数据包
void Task6(void *pvParameters)
{	
    while(1)
    {
//发
		//uasrt_3_Printf("你好12345ABCD\r\n");
		//vTaskDelay(pdMS_TO_TICKS(1000)); // 延时1秒
//收
//		if (uasrt_3_RxFlag ==1 )// 检查是否有新的数据接收
//			{
//				//发送格式:	@12345\r\n
//				LED1 =! LED1;
//				uasrt_3_Printf("OK成功收到啦！\r\n");//接收提示
//				uasrt_3_RxFlag = 0;//数据包标志位清零
//			}		
    }
}

//任务7_发送数据到队列,并使用互斥信号量保护OLED显示屏
void Task7(void *pvParameters)
{
    int Task7_data = 0;
    while(1)
    {
     	Task7_data++;
    	xQueueSend(xQueue, &Task7_data, portMAX_DELAY);//将Task7_data发送到队列xQueue，并等待直到队列有空间（portMAX_DELAY）。
		if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE)//获取互斥信号量xMutex，并等待直到获取成功（portMAX_DELAY）
		{
			OLED_Printf(0, 0, OLED_8X16, "Task7:%d", Task7_data);
			OLED_Update();
			xSemaphoreGive(xMutex);//释放互斥信号量xMutex
		}
		vTaskDelay(pdMS_TO_TICKS(1000)); // 延时1秒
    }
}

//任务8_从队列接收数据并使用互斥信号量保护OLED显示屏
void Task8(void *pvParameters)
{
    int Task8_data;
    while(1)
    {
        if(xQueueReceive(xQueue, &Task8_data, portMAX_DELAY))//从队列xQueue接收数据，并等待直到有数据可用（portMAX_DELAY）
        {
			if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE)//获取互斥信号量xMutex，并等待直到获取成功（portMAX_DELAY）
			{
				OLED_Printf(0, 16, OLED_8X16, "Task8:%d", Task8_data);
				OLED_Update();
				xSemaphoreGive(xMutex);//释放互斥信号量xMutex
			}
        }
    }
}

// 任务9_设置事件标志
void Task9(void *pvParameters)
{	
    while(1)
    {
		vTaskDelay(pdMS_TO_TICKS(5000));// 延时5秒
		LED1 =! LED1;
		// 设置事件标志 BIT_0
		xEventGroupSetBits(xEventGroup, BIT_0);
	}
}

// 任务10_等待事件9标志
void Task10(void *pvParameters)
{	
    while(1)
    {
        // 等待事件标志 BIT_0 被设置
        xEventGroupWaitBits(xEventGroup, BIT_0, pdTRUE, pdFALSE, portMAX_DELAY);
        // 执行任务10的操作
        OLED_Printf(0, 0, OLED_8X16, "Task10");
        OLED_Update();
    }
}

// 任务11_等待事件9标志
void Task11(void *pvParameters)
{	
    while(1)
    { 
        // 等待事件标志 BIT_0 被设置
		xEventGroupWaitBits(xEventGroup, BIT_0, pdTRUE, pdFALSE, portMAX_DELAY);
        // 执行任务11的操作
        OLED_Printf(0, 16, OLED_8X16, "Task11");
        OLED_Update();
    }
}

int main(void)
{
	LED_Init();
	Buzzer_Init();
	OLED_Init();
	Timer_Init();
	Key_Init();
	uasrt_3_Init(115200); //蓝牙为115200

	//创建，队列、互斥信号、软件定时器、事件标志、任务、并启动：软件定时器、调度器
	CreateTasksAndStartScheduler();
	return 0;
}

void TIM1_UP_IRQHandler(void)
{
	static uint16_t Count;

	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();
		Count++;

		if(Count >= 1000)
		{
			Count =0;
			if (!y)
			{
				if(mode == 2)
				{
					f--;
					if (f == 0)
					{
						y = 1;
						Buzz = 1;
					}	
				}				
			}
			
			if(mode == 1)
			{
				sec++;
				if (sec >= 60)
					{
						sec = 0;
						minutes++;
							if (minutes >= 60)
							{
								minutes = 0;
								time++;
									if (time >= 24)
									{
										time = 0;
									}
							}	
					}
			}
		}
	}
	TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
}
