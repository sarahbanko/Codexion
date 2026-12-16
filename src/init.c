#include "codexion.h"

// separação das responsabilidades de inicialização dos componentes da struct que precisamos

int allocate_resources(t_coder **coders, t_shared *shared)
{
    int n;

    n = shared->args->number_of_coders;
    shared->dongles = malloc(sizeof(t_dongle) * n);
    *coders = malloc(sizeof(t_coder) * n);
    if (shared->dongles == NULL || *coders == NULL)
    {
        free_resources(*coders, shared);
		return (0);
    }
    return (1);
}

int	init_dongles(t_shared *shared)
{
	int	i;

	i = 0;
	while (i < shared->args->number_of_coders)
	{
		if (pthread_mutex_init(&shared->dongles[i].mutex,
				NULL) != 0)
        {
            destroy_dongles(shared, i);
			return (0);
		}
        if ((pthread_cond_init(&shared->dongles[i].cond, NULL) != 0))
        {
            pthread_mutex_destroy(&shared->dongles[i].mutex);
            destroy_dongles(shared, i);
            return (0);
        }
        shared->dongles[i]. available = 1;
        shared->dongles[i].cooldown_until = 0;
        shared->dongles[i].request_counter = 0;
        shared->dongles[i].heap.size_request = 0;
		i++;
	}
	return (1);
}

void init_coders(t_coder *coder, t_shared *shared)
{
    int i;

    i = 0;
    while (i < shared->args->number_of_coders)
    {
        coder[i].id = i;
        coder[i].shared = shared;
        coder[i].last_compile_start = shared->start_time;
        coder[i].compile_count = 0;
        i++;
    }
}

int create_thread(t_coder *coder)
{
    int i;

    i = 0;
    while (i < coder->shared->args->number_of_coders)
    {
        if (pthread_create(&coder[i].thread, NULL, work, &coder[i]) != 0)
            break;
        i++;
    }
    return (i);
}

int join_thread(t_coder *coder, int created)
{
    int i;
    int status;

    i = 0;
    status = 1;
    while (i < created)
    {
        if (pthread_join(coder[i].thread, NULL) != 0)
            status = 0;
        i++;
    }
    return (status);
}
// queremos retornar o status para saber se todas as threads tiveram seu join corretamente, em caso de erro retornamos 0. Então não podemos chamar o destroy dongles, pois não sabemos se tem algum mutex preso em execução de alguma thread.