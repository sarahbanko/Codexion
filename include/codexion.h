/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrperei <adrperei@c3r1p3.42sp.org.br>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:13:19 by adrperei          #+#    #+#             */
/*   Updated: 2026/12/09 13:13:19 by adrperei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "parser.h"
# include <pthread.h>

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
}	t_dongle;

typedef struct s_shared
{
	t_args			*args;
	t_dongle		*dongles;
	unsigned int	number_of_coders;
}	t_shared;

typedef struct s_coder
{
	pthread_t		thread;
	int				id;
	int				compile_count;
	long long		last_compile_start;
	t_shared		*shared;
}	t_coder;

void	*work(void *arg);

#endif
