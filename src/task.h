#include <stdint.h>
#include "task_config.h"
#ifndef TASK_H
#define TASK_H

struct Task_Handler;
typedef void (*task_func)(struct Task_Handler *task, void* userData);


struct Task_Handler
{
    struct Task_Handler* next;
    uint32_t period;
    uint32_t deadline;
#if CFG_TASK_DEBUG
    char *name;
    uint32_t measure_period;
#endif
    task_func func;
    void* userData;


};


#if CFG_TASK_DEBUG
struct Task_Statistic
{
    char *name;
    uint32_t measure_period;
};
#endif

int8_t task_add(struct Task_Handler* task, uint32_t period, task_func f, void* userData);
int8_t task_remove(struct Task_Handler* task);
int8_t tasks_run(void);
#if CFG_TASK_DEBUG
int8_t task_info_get(struct Task_Handler* task, struct Task_Statistic* data);
#endif




#endif
