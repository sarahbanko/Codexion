#include "include/parser.h"

static int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

static int	check_overflow(char *str)
{
	while (*str == '0')
		str++;
	if (strlen(str) > 10)
		return (1);
	if (strlen(str) == 10 && strcmp(str, "2147483647") > 0)
		return (1);
	return (0);
}

static int	validate_number(char *str)
{
	int	j;

	if (str[0] == '\0')
	{
		printf("Empty parameter!\n");
		return (0);
	}
	j = 0;
	while (ft_isdigit(str[j]))
		j++;
	if (str[j] != '\0')
	{
		printf("Invalid parameter!\n");
		return (0);
	}
	if (check_overflow(str))
	{
		printf("Numeric overflow!\n");
		return (0);
	}
	return (1);
}

static void	fill_args(t_args *args, char **argv)
{
	args->number_of_coders = atoi(argv[1]);
	args->time_to_burnout = atoi(argv[2]);
	args->time_to_compile = atoi(argv[3]);
	args->time_to_debug = atoi(argv[4]);
	args->time_to_refactor = atoi(argv[5]);
	args->number_of_compiles_required = atoi(argv[6]);
	args->dongles_cooldown = atoi(argv[7]);
	args->scheduler = argv[8];
}

int	parser(int argc, t_args *args, char **argv)
{
	int	i;

	i = 1;
	while (i < (argc - 1))
	{
		if (!validate_number(argv[i]))
			return (0);
		if (i == 1 && atoi(argv[i]) == 0)
		{
			printf("Invalid number of coders!\n");
			return (0);
		}
		i++;
	}
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
	{
		printf("Invalid scheduler!\n");
		return (0);
	}
	fill_args(args, argv);
	return (1);
}