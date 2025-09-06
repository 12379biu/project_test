#include "my_task.h"

#define 	Delay_ms(ms)	vTaskDelay(pdMS_TO_TICKS(ms))

/* 任务属性赋值 */
TaskBase::TaskBase (const char * const Name,const uint16_t Size,UBaseType_t Pri):
pcName(Name),Task_Size(Size),Priority(Pri),Handler(NULL)
{
    xTaskCreate(App,pcName,Task_Size,this,Priority,&Handler);
}

/* 任务函数成员，调用纯虚函数 */
void TaskBase::App(void *arg)
{
    TaskBase *p = static_cast<TaskBase*>(arg);
    p->task(NULL);
}

 /* 删除任务 */
void TaskBase::deleteTask()
{
    if (Handler != NULL)
    {
        vTaskDelete(Handler);
        Handler = NULL;
    }
}


/*timers------------------------------------------------------*/
TimBase::TimBase(const char * const Name,const TickType_t Ticks,const UBaseType_t x,void * const ID,TimerCallbackFunction_t Function)
:pcName(Name),xTimerPeriodInTicks(Ticks),uxAutoReload(x),pvTimerID(ID),pxCallbackFunction(Function)
{
    Handle = xTimerCreate(
        pcName,                // 定时器名称
        xTimerPeriodInTicks,     // 定时器周期 (500ms)
        uxAutoReload,                 // 自动重载 (周期性)
        pvTimerID,                   // 定时器ID
        pxCallbackFunction ); 
}

BaseType_t TimBase::Start()
{
    if (Handle)
        return xTimerStart(Handle,portMAX_DELAY);
    return pdFAIL;
}


BaseType_t TimBase::Change(const TickType_t Ticks)
{
    if (Handle)
        return xTimerChangePeriod(Handle,Ticks,portMAX_DELAY);
    return pdFAIL;
}

BaseType_t TimBase::Stop()
{
    if (Handle) 
        return xTimerStop(Handle, portMAX_DELAY);
    return pdFAIL;
}
/* end------------------------------------------------------------------ */
