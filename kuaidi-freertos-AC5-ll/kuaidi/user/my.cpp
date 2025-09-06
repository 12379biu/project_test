#include "main.h"
#include "gpio.h"
#include "my_task.h"

class Main_Task:public TaskBase{
public:
Main_Task():TaskBase("main_task",128,1){};
virtual void task(void *arg)
{
    while(1)
    {	  
		vTaskDelay(pdMS_TO_TICKS(1));
    }
}	
};
Main_Task maintask;

/*end-------------------------------------------------*/
