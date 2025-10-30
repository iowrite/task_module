#include <stdint.h>
#include <stdint.h>
#include <stdbool.h>
#include "task_port.h"
#include "task.h"


static int s_task_count = 0;
static bool s_task_runing = false;
static struct Task_Handler *s_task_list_head;


int8_t task_add(struct Task_Handler* task, uint32_t period, task_func f, void* userData)
{
    if (!task || !f ) {
        return -1; // Return error if any parameter is invalid
    }
    task->period = period;

    task_remove(task); // Centralize removal logict); 

    if(!s_task_runing)
    {
        period = 0;
    }

    static uint32_t last_add;
    uint32_t now = task_port_get_tick_ms();
    if(now < last_add)  // uint232_t overflow
    {
        struct Task_Handler** current = &s_task_list_head;
        while (*current) {
            (*current)->deadline = 0+(*current)->period;        // reset deadline
            current = &(*current)->next;
        }
    }
    task->deadline = now + period;
    task->func = f;
    task->userData = userData;

    struct Task_Handler** current = &s_task_list_head;
    while (*current && ((*current)->deadline <= task->deadline)) {
        current = &(*current)->next;
    }
    task->next = *current;
    *current = task;

    s_task_count++;
    last_add = now;
    return 0;
}

int8_t task_remove(struct Task_Handler* task)
{
    struct Task_Handler** current = &s_task_list_head;
    while (*current) {
        if (*current == task) {         // find target task
            *current = task->next;
            s_task_count--;
            break;
        }
        current = &(*current)->next;
    }
    return 0;
}


int8_t tasks_run(void)
{
    s_task_runing = true;

    uint64_t currentTicks = task_port_get_tick_ms();
    while (s_task_list_head && (currentTicks >= s_task_list_head->deadline)) {
        struct Task_Handler* task = s_task_list_head;
        s_task_list_head = task->next; // Remove expired timer
        task->func(task, task->userData); // Execute callback
        task_add(task, task->period, task->func, task->userData);
        
    }
    return 0;

}










