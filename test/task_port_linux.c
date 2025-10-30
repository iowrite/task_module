#include <time.h>
#include <sys/time.h>
#include "task_port.h"

uint32_t task_port_get_tick_ms(void)
{


    struct timeval tv; 
    gettimeofday(&tv, NULL);
    uint32_t now_ms = (uint32_t)(tv.tv_sec*1000+tv.tv_usec/1000);
    return now_ms;

}

