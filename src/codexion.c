/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrperei <adrperei@c3r1p3.42sp.org.br>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:13:19 by adrperei          #+#    #+#             */
/*   Updated: 2026/12/09 13:13:19 by adrperei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
	second = (coder->id + 1) % shared->number_of_coders;
	if (first > second)
	{
		first = second;
		second = coder->id;
	}
	pthread_mutex_lock(&shared->dongles[first].mutex);
	printf("# %d took a dongle\n", coder->id + 1);
	if (first == second)
	{
		pthread_mutex_unlock(&shared->dongles[first].mutex);
		return (NULL);
	}
	pthread_mutex_lock(&shared->dongles[second].mutex);
	printf("# %d took another dongle\n", coder->id + 1);
	pthread_mutex_unlock(&shared->dongles[second].mutex);
	pthread_mutex_unlock(&shared->dongles[first].mutex);
	return (NULL);
}
