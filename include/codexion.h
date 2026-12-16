#ifndef CODEXION_H
# define CODEXION_H

# include "parser.h"
# include <pthread.h>
# include <unistd.h>

typedef struct s_request
{
	int					id;
	unsigned long 		arrival;
	long long			deadline;

}	t_request;

typedef struct s_heap
{
	t_request 	array[2];
	int			size_request;

} t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t cond;
	int				available;
	long 			cooldown_until;
	unsigned long 	request_counter;
	t_heap			heap;
}	t_dongle;

typedef struct s_shared
{
	t_args			*args;
	t_dongle		*dongles;
	long			start_time;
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
int allocate_resources(t_coder **coders, t_shared *shared);
int	init_dongles(t_shared *shared);
void init_coders(t_coder *coder, t_shared *shared);
int create_thread(t_coder *coder);
int join_thread(t_coder *coder, int created);

int	destroy_dongles(t_shared *shared, int initialized);
void free_resources(t_coder *coder, t_shared *shared);

int take_dongle(t_dongle *dongle);
int release_dongle(t_dongle *dongle, int cooldown);

long get_time_ms(void);
long get_elapsed_time(t_shared *shared);

int has_priority(t_request *request1, t_request *request2, char *scheduler);
int heap_push(t_request *request, t_heap *heap, char *scheduler);
t_request *heap_peek(t_heap *heap);
int heap_pop(t_heap *heap);


#endif
