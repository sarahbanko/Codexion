#include "codexion.h"

void	*work(void *arg)
{
	t_coder		*coder;
	t_shared	*shared;
	int			first;
	int			second;

	coder = (t_coder *)arg;
	shared = coder->shared;
	first = coder->id;
	second = (coder->id + 1) % shared->args->number_of_coders;
	if (first > second)
	{
		first = second;
		second = coder->id;
	}
	if (!take_dongle(&shared->dongles[first]))
		return (NULL);
	printf("# %d took a dongle\n", coder->id + 1);	
	if (first == second)
	{
		release_dongle(&shared->dongles[first]);
		return (NULL);
	}
	if (!take_dongle(&shared->dongles[second]))
	{
		release_dongle(&shared->dongles[first]);
		return (NULL);
	}
	printf("# %d took another dongle\n", coder->id + 1);
	release_dongle(&shared->dongles[second]);
	release_dongle(&shared->dongles[first]);
	return (NULL);
}
