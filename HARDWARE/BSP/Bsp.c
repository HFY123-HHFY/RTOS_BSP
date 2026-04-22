#include "Bsp.h"

TaskHandle_t Task1Handle = NULL;//任务1句柄
TaskHandle_t Task2Handle = NULL;//任务2句柄
TaskHandle_t Task3Handle = NULL;//任务3句柄
TaskHandle_t Task4Handle = NULL;//任务4句柄
TaskHandle_t Task5Handle = NULL;//任务5句柄
TaskHandle_t Task6Handle = NULL;//任务6句柄
TaskHandle_t Task7Handle = NULL;//任务7句柄
TaskHandle_t Task8Handle = NULL;//任务8句柄
TaskHandle_t Task9Handle = NULL;//任务9句柄
TaskHandle_t Task10Handle = NULL;//任务10句柄
TaskHandle_t Task11Handle = NULL;//任务11句柄

QueueHandle_t xQueue;//定义队列句柄,队列声明
SemaphoreHandle_t xMutex;//定义互斥信号量

EventGroupHandle_t xEventGroup;//定义事件标志组句柄

//窗口OLED显示
void windowOLED(const char* line1, const char* line2, const char* line3)
{
    //OLED_Clear();
    OLED_Printf(0, 0, OLED_8X16, (char *)line1);
    OLED_Printf(0, 16, OLED_8X16, (char *)line2);
    OLED_Printf(0, 32, OLED_8X16, (char *)line3);
    OLED_Update();
}

// 任务句柄声明函数
void CreateTasksAndStartScheduler(void)
{   
    // 创建队列
	xQueue = xQueueCreate(10, sizeof(int));//创建一个长度为10，每个元素大小为int的队列
    // 队列创建失败，进入死循环
    if (xQueue == NULL)
    {
        while(1);
    }

    // 创建互斥信号量
    xMutex = xSemaphoreCreateMutex();
    //如果互斥信号量创建失败，进入死循环
    if (xMutex == NULL)
    {
        while(1);
    }

    //创建一个软件定时器，定时1秒
    TimerHandle_t xTimer = xTimerCreate("Timer", pdMS_TO_TICKS(1000), pdTRUE, 0, vTimerCallback);
    // 创建定时器失败，进入死循环
    if (xTimer == NULL)
    {
        while(1);
    }

    //启动定时器
    xTimerStart(xTimer, 0);
    //如果定时器启动失败，进入死循环
    if (xTimerStart(xTimer, 0) != pdPASS)
    {
        while(1);
    }

    // 创建事件标志组
    xEventGroup = xEventGroupCreate();
    // 事件标志组创建失败，进入死循环
    if (xEventGroup == NULL)
    {
        while(1);
    }

    // 创建任务1_时钟_刷新OLED
    if (xTaskCreate(Task1, "Task1", 128, NULL, 1, &Task1Handle) != pdPASS)
    {
        while(1);
    }

    // 创建任务2_闪灯
    if (xTaskCreate(Task2, "Task2", 128, NULL, 1, &Task2Handle) != pdPASS)
    {
        while(1);
    }
    
    // 创建任务3_按键扫描
    if (xTaskCreate(Task3, "Task3", 128, NULL, 1, &Task3Handle) != pdPASS)
    {
        while(1);
    }

    // 创建任务4_串口收发一个字符或一个数字
    // if (xTaskCreate(Task4, "Task4", 128, NULL, 1, &Task4Handle) != pdPASS)
    // {
    //     while(1);
    // }

    // 创建任务5_串口收发HEX数据包
    if (xTaskCreate(Task5, "Task5", 128, NULL, 1, &Task5Handle) != pdPASS)
    {
        while(1);
    }

    // 创建任务6_串口收发文本数据包
    // if (xTaskCreate(Task6, "Task6", 128, NULL, 1, &Task6Handle) != pdPASS)
    // {
    //     while(1);
    // }

    // 创建任务7_发送数据到队列,并使用互斥信号量保护OLED显示屏
    // if (xTaskCreate(Task7, "Task7", 128, NULL, 1, &Task7Handle) != pdPASS)
    // {
    //     while(1);
    // }

    // 创建任务8_从队列接收数据并使用互斥信号量保护OLED显示屏
    // if (xTaskCreate(Task8, "Task8", 128, NULL, 1, &Task8Handle) != pdPASS)
    // {
    //     while(1);
    // }

    // 创建任务9_设置事件标志
    // if (xTaskCreate(Task9, "Task9", 128, NULL, 3, &Task9Handle) != pdPASS)
    // {
    //     while(1);
    // }

    // 创建任务10_等待事件9标志
    // if (xTaskCreate(Task10, "Task10", 128, NULL, 1, &Task10Handle) != pdPASS)
    // {
    //     while(1);
    // }
    
    // 创建任务11_等待事件9标志
    // if (xTaskCreate(Task11, "Task11", 128, NULL, 2, &Task11Handle) != pdPASS)
    // {
    //     while(1);
    // }

    vTaskStartScheduler();    // 启动调度器

    // 如果调度器启动失败，进入死循环
    while(1)
    {   

    }
}
