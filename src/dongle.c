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
            remaining = dongle->cooldown_until - now;
            if (clock_gettime(CLOCK_REALTIME, &deadline) != 0)
            {
                pthread_mutex_unlock(&dongle->mutex);
                return (0);
            }
            deadline.tv_sec += remaining / 1000;
            deadline.tv_nsec += (remaining % 1000) * 1000000L;
            if (deadline.tv_nsec >= 1000000000L)
            {
                deadline.tv_sec++;
                deadline.tv_nsec -= 1000000000L;
            }
            status = pthread_cond_timedwait(&dongle->cond,
                    &dongle->mutex, &deadline);
        }
        if (status != 0 && status != ETIMEDOUT)
        {
            pthread_mutex_unlock(&dongle->mutex);
            return (0);
        }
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
