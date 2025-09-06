#ifndef MY_TASK_H
#define MY_TASK_H

#ifdef __cplusplus
extern "C"{
#endif
#include "FreeRTOS.h"
#include "timers.h" 
#include "task.h"
#include "cmsis_os.h"
class TaskBase{
protected:
/* 任务属性定义 */
	const char * const pcName;
	const uint16_t Task_Size;
	UBaseType_t Priority;
	TaskHandle_t Handler;

public:
	TaskBase (const char * const Name,const uint16_t Size,UBaseType_t Pri);
	virtual void task(void *arg) = 0;//纯虚任务函数
	static void App(void *arg);
	TaskHandle_t getHandle(){return Handler;}/* 获取句柄 */
	void deleteTask(); /* 删除任务 */
};
	
class TimBase{
protected:
/* 任务属性定义 */
	TimerHandle_t Handle;
	const char * const pcName;             	  // 定时器名称
	const TickType_t xTimerPeriodInTicks;     // 定时器周期 (500ms)
	const UBaseType_t uxAutoReload;           // 自动重载 (周期性)
	void * const pvTimerID;                   // 定时器ID
	TimerCallbackFunction_t pxCallbackFunction;// 回调函数
public:
	TimBase(const char * const Name,const TickType_t Ticks,
	const UBaseType_t uxAutoReload,void * const ID,TimerCallbackFunction_t Function);
	BaseType_t Start();
	BaseType_t Stop();
	BaseType_t Change(const TickType_t Ticks);
	TimerHandle_t Get_Handle(){return Handle;}
};
#ifdef __cplusplus
}

#endif
#endif
