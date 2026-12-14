#include "codexion.h"
#include <time.h>

//pegar a hora atual em milissegundos
long get_time_ms(void)
{
    struct  timespec now;
    long ms;
    
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return (-1);
    ms = ((now.tv_sec * 1000) + (now.tv_nsec / 1000000));
    return (ms);
}
//calcular quanto tempo passou desde o inicio da simulação
long get_elapsed_time(t_shared *shared)
{
    long elapsed_time;
    long now;

    now = get_time_ms();
    if (now == -1)
        return (-1);
    elapsed_time = now - shared->start_time;
    return (elapsed_time);
}