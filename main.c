#include "codexion.h"

int	main(int argc, char **argv)
{
	t_args			args;
	t_shared		shared;
	t_coder			*coders;
	int	created;

	if (argc != 9)
	{
		printf("Invalid number of parameters!\n");
		return (1);
	}
	if (!parser(argc, &args, argv))
		return (1);
	shared.args = &args;
	if (!allocate_resources(&coders, &shared))
	return (1);
	if (!init_dongles(&shared))
	{
		free_resources(coders, &shared);
		return (1);
	}
	shared.start_time = get_time_ms();
	if (shared.start_time == -1)
	{
		destroy_dongles(&shared, args.number_of_coders);
		free_resources(coders, &shared);
		return (1);
	}
	init_coders(coders, &shared);
	created = create_thread(coders);
	if (!join_thread(coders, created))
		return (1);
	if (!destroy_dongles(&shared, args.number_of_coders))
		return (1);
	free_resources(coders, &shared);
	return (created != args.number_of_coders);
}
