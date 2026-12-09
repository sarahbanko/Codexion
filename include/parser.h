#ifndef PARSER_H
#define PARSER_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_args
{
	unsigned int number_of_coders;
	unsigned int time_to_burnout;
	unsigned int time_to_compile;
	unsigned int time_to_debug;
	unsigned int time_to_refactor;
	unsigned int number_of_compiles_required;
	unsigned int dongles_cooldown;
	char *scheduler; 
} t_args;

int	parser(int argc, t_args *args, char **argv);

#endif
