/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrperei <adrperei@c3r1p3.42sp.org.br>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:13:19 by adrperei          #+#    #+#             */
/*   Updated: 2026/12/09 13:13:19 by adrperei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_args			args;
	t_shared		shared;
	t_coder			*coders;
	unsigned int	initialized;
	unsigned int	created;

	if (argc != 9)
	{
		printf("Invalid number of parameters!\n");
		return (1);
	}
	if (!parser(argc, &args, argv))
		return (1);
	shared.number_of_coders = args.number_of_coders;
	shared.dongles = malloc(sizeof(t_dongle) * args.number_of_coders);
	coders = malloc(sizeof(t_coder) * args.number_of_coders);
	if (shared.dongles == NULL || coders == NULL)
	{
		printf("memory allocation failed\n");
		free(shared.dongles);
		free(coders);
		return (1);
	}
	initialized = 0;
	while (initialized < args.number_of_coders)
	{
		if (pthread_mutex_init(&shared.dongles[initialized].mutex,
				NULL) != 0)
		{
			printf("mutex initialization failed\n");
			while (initialized > 0)
			{
				initialized--;
				pthread_mutex_destroy(&shared.dongles[initialized].mutex);
			}
			free(shared.dongles);
			free(coders);
			return (1);
		}
		initialized++;
	}
	created = 0;
	while (created < args.number_of_coders)
	{
		coders[created].id = created;
		coders[created].shared = &shared;
		if (pthread_create(&coders[created].thread, NULL, work,
				&coders[created]) != 0)
		{
			printf("thread creation failed\n");
			break ;
		}
		created++;
	}
	initialized = 0;
	while (initialized < created)
	{
		pthread_join(coders[initialized].thread, NULL);
		initialized++;
	}
	initialized = 0;
	while (initialized < args.number_of_coders)
	{
		pthread_mutex_destroy(&shared.dongles[initialized].mutex);
		initialized++;
	}
	free(shared.dongles);
	free(coders);
	if (created != args.number_of_coders)
		return (1);
	return (0);
}
