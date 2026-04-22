#ifndef __BSP_H
#define __BSP_H

#include "FreeRTOS.h"//FreeRTOS头文件
#include "task.h"//任务头文件
#include "queue.h"//队列头文件
#include "semphr.h" //信号量头文件
#include "timers.h"//软件定时器头文件
#include "event_groups.h"//事件标志组头文件
#include "OLED.h"
 #include "Delay.h"
#include "led.h"
#include "Timer.h"
#include "key.h"
#include "usart_3.h"

// 任务函数声明
extern void Task1(void *pvParameters);
extern void Task2(void *pvParameters);
extern void Task3(void *pvParameters);
extern void Task4(void *pvParameters);
extern void Task5(void *pvParameters);
extern void Task6(void *pvParameters);
extern void Task7(void *pvParameters);
extern void Task8(void *pvParameters);
extern void Task9(void *pvParameters);
extern void Task10(void *pvParameters);
extern void Task11(void *pvParameters);

extern QueueHandle_t xQueue;//定义队列句柄,队列声明
extern SemaphoreHandle_t xMutex;//定义互斥信号量
extern void vTimerCallback(TimerHandle_t xTimer);//软件定时器回调函数
extern EventGroupHandle_t xEventGroup;//定义事件标志组句柄

void windowOLED(const char* line1, const char* line2, const char* line3);//窗口OLED显示
void CreateTasksAndStartScheduler(void);//创建，队列、互斥信号、软件定时器、事件标志、任务、并启动：软件定时器、调度器

#endif
