#include "codexion.h"
// arquivo para funções de limpeza


int	destroy_dongles(t_shared *shared, int initialized) // recebemos initialized para poder utilizar no caso de falha e no final da main
{
    int status;

    status = 1;
    while (initialized > 0)
    {
        initialized--;
        if (pthread_cond_destroy(&shared->dongles[initialized].cond) != 0)
            status = 0;
        else if (pthread_mutex_destroy(&shared->dongles[initialized].mutex) != 0)
            status = 0;
    }
    return (status);
} // retorna 1 em caso de sucesso

void free_resources(t_coder *coder, t_shared *shared)
{
    free(shared->dongles);
    free(coder);
}
