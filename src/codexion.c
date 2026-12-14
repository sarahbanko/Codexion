#include "codexion.h"
#include <unistd.h>

void	*work(void *arg)
{
	t_coder		*coder;
	t_shared	*shared;
	int			first;
	int			second;
	long		timestamp;

	coder = (t_coder *)arg;
	shared = coder->shared;
	first = coder->id;
	second = (coder->id + 1) % shared->args->number_of_coders;
	if (first > second)
	{
		first = second;
		second = coder->id;
	}
	// copilar a quantidade de vezes informada na linha de comando
	while (coder->compile_count < shared->args->number_of_compiles_required)
	{
		if (!take_dongle(&shared->dongles[first]))
		return (NULL);
		// salvar qual horário o dongle foi adquirido // ft calcula quanto tempo se passou desde o começo da simulação
		timestamp = get_elapsed_time(shared);
		if (timestamp == -1)
		{
			release_dongle(&shared->dongles[first], shared->args->dongles_cooldown);
			return (NULL);
		}
		printf("%ld %d has taken a dongle\n", timestamp, coder->id + 1);
		if (first == second)
		{
			release_dongle(&shared->dongles[first], shared->args->dongles_cooldown);
			return (NULL);
		}
		if (!take_dongle(&shared->dongles[second]))
		{
			release_dongle(&shared->dongles[first], shared->args->dongles_cooldown);
			return (NULL);
		}
		timestamp = get_elapsed_time(shared);
		if (timestamp == -1)
		{
			release_dongle(&shared->dongles[second], shared->args->dongles_cooldown);
			release_dongle(&shared->dongles[first], shared->args->dongles_cooldown);
			return (NULL);
		}
		printf("%ld %d has taken a dongle\n", timestamp, coder->id + 1);
		coder->last_compile_start = get_time_ms();
		if (coder->last_compile_start == -1)
		{
			release_dongle(&shared->dongles[second], shared->args->dongles_cooldown);
			release_dongle(&shared->dongles[first], shared->args->dongles_cooldown);
			return (NULL);
		}
		timestamp = coder->last_compile_start - shared->start_time;
		printf("%ld %d is compiling\n", timestamp, coder->id + 1);
		// temporário para poder fazer os testes
		if (usleep(shared->args->time_to_compile * 1000L) != 0)
		{
			release_dongle(&shared->dongles[second], shared->args->dongles_cooldown);
			release_dongle(&shared->dongles[first], shared->args->dongles_cooldown);
			return (NULL);
		}
		coder->compile_count += 1;
		release_dongle(&shared->dongles[second], shared->args->dongles_cooldown);
		release_dongle(&shared->dongles[first], shared->args->dongles_cooldown);
		timestamp = get_elapsed_time(shared);
		if (timestamp == -1)
		return (NULL);
		printf("%ld %d is debugging\n", timestamp, coder->id + 1);
		// temporário para poder fazer os testes
		if (usleep(shared->args->time_to_debug * 1000L) != 0)
		return (NULL);
		timestamp = get_elapsed_time(shared);
		if (timestamp == -1)
		return (NULL);
		printf("%ld %d is refactoring\n", timestamp, coder->id + 1);
		// temporário para poder fazer os testes
		if (usleep(shared->args->time_to_refactor * 1000L) != 0)
		return (NULL);
	}
	return (NULL);
}

