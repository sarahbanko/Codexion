#include "parser.h"

int	main(int argc, char **argv)
{
	t_args	args;

	if (argc != 9)
	{
		printf("Invalid number of parameters!\n");
		return (1);
	}
	if (!parser(argc, &args, argv))
		return (1);
	return (0);
}