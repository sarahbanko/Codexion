#include "codexion.h"
#include <time.h>
#include <errno.h>

int take_dongle(t_dongle *dongle)
{
    long            now;
    long            remaining;
    struct timespec deadline;
    int             status;

    if (pthread_mutex_lock(&dongle->mutex) != 0)
        return (0);
    now = get_time_ms();
    if (now == -1)
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }
    while (dongle->available != 1 || now < dongle->cooldown_until)
    {
        if (dongle->available != 1)
            status = pthread_cond_wait(&dongle->cond, &dongle->mutex);
        else
        {
            // descobrir quanto tempo falta para acabar o cooldown
            remaining = dongle->cooldown_until - now;
            // pegar o horario atual do sistema
            if (clock_gettime(CLOCK_REALTIME, &deadline) != 0)
            {
                pthread_mutex_unlock(&dongle->mutex);
                return (0);
            }
            // para transformar no horario exato do tempo de espera
            deadline.tv_nsec += remaining * 1000000L; // p/ converter em nanossegundo e somamos
            deadline.tv_sec += deadline.tv_nsec / 1000000000L; // p/ extrair os segundos inteiros do nanossegundos e somar 
            deadline.tv_nsec %= 1000000000L; // para pegar o resto (os nanossegundos q sobraram)
            status = pthread_cond_timedwait(&dongle->cond,
                    &dongle->mutex, &deadline);
        }
        if (status != 0 && status != ETIMEDOUT)
        {
            pthread_mutex_unlock(&dongle->mutex);
            return (0);
        }
        // atualizar a hora para nova comparação no while
        now = get_time_ms();
        if (now == -1)
        {
            pthread_mutex_unlock(&dongle->mutex);
            return (0);
        }
    }
    dongle->available = 0;
    if (pthread_mutex_unlock(&dongle->mutex) != 0)
        return (0);
    return (1);
}

int release_dongle(t_dongle *dongle, int cooldown)
{
    long now;
    if (pthread_mutex_lock(&dongle->mutex) != 0)
        return (0);
    now = get_time_ms();
    if (now == -1)
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }
    // registra quando o cooldown vai terminar
    dongle->cooldown_until = now + cooldown;
    dongle->available = 1;
    if (pthread_cond_broadcast(&dongle->cond) != 0)
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }
    if (pthread_mutex_unlock(&dongle->mutex) != 0)
        return (0);
    return (1);
}
