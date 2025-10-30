#include <stdio.h>
#include "task.h"

struct Task_Handler t1;
struct Task_Handler t2;
struct Task_Handler t3;


void t1_f(struct Task_Handler *task, void* userData)
{
    printf("111111111111111111111\n");
}

void t2_f(struct Task_Handler *task, void* userData)
{
    printf("22222222222222222222222222222222\n");
}

void t3_f(struct Task_Handler *task, void* userData)
{
    printf("33333333333333333333333333333333333333333333333\n");
}


int main(void)
{
    printf("program start\n");

    task_add(&t1, 1000, t1_f, NULL);

    task_add(&t2, 1000, t2_f, NULL);

    task_add(&t3, 1000, t3_f, NULL);


    while(1)
    {
        tasks_run();
    }


    
    printf("program end\n");
    return 0;
}