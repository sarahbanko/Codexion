#include "codexion.h"

int take_dongle(t_dongle *dongle)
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
    while (dongle->available != 1 || now < dongle->cooldown_until)
    {
        if (pthread_cond_wait(&dongle->cond, &dongle->mutex) != 0)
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
