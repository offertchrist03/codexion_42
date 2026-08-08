/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 16:37:22 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 11:11:53 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "colors.h"
# include "log.h"
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define FAIL -1
# define NONE 0
# define SUCCESS 1

# define TRUE 1
# define FALSE 0

# define TEST 0

# define MIN_TIME 0
# define MAX_TIME 7200000

# define ZERO_CODERS 2
# define MS_IN_US 1000
# define MS_IN_NS 1000000

/*
** Forward declarations
*/
typedef struct s_sim		t_sim;
typedef struct s_coder		t_coder;
typedef struct s_dongle		t_dongle;
typedef struct s_request	t_request;
typedef struct s_heap		t_heap;

/*
** Program arguments
*/
typedef struct s_arguments
{
	int						number_of_coders;
	long					burnout;
	long					compile;
	long					debug;
	long					refactor;
	int						compiles_required;
	long					cooldown;
	int						use_edf;
}							t_arguments;

/*
** USB Dongle
*/
struct						s_dongle
{
	int						id;
	pthread_cond_t			dongle_cond;
	pthread_mutex_t			dongle_mutex;
	pthread_mutex_t			heap_mutex;
	t_coder					*heap[2];
	int						is_held;
	long long				available_at;
};

/*
** One coder = one thread
*/
struct						s_coder
{
	int						id;
	pthread_t				thread;
	pthread_mutex_t			coder_mutex;
	t_dongle				*first;
	t_dongle				*second;
	int						compile_count;
	long long				last_compile_start;
	long long				deadline;
	t_sim					*sim;
};

# define STOPPED -1
# define PAUSED 0
# define RUNNING 1

/*
** Global simulation
*/
struct						s_sim
{
	t_arguments				*arg;
	long long				start_ms;
	int						status;
	pthread_t				monitor_thread;
	pthread_mutex_t			print_mutex;
	pthread_mutex_t			sim_mutex;
	pthread_mutex_t			time_mutex;
	pthread_cond_t			sim_cond;
	t_coder					*coders;
	t_dongle				*dongles;
};

// log
void						log_coder(t_coder *coder, char *s);
void						log_error(int show_usage, const char *s);

void						log_text(t_sim *sim, int hide_time, char *s,
								int color);
void						show_dongle(t_sim *sim, t_dongle *dongle);
void						show_coder(t_coder *coder,
								pthread_mutex_t *print_mutex);
void						print_coders(t_sim *sim);
void						print_arguments(t_sim *sim, t_arguments *arguments);

// utils
int							is_numeric(char *s);
long long					ft_atol(const char *nptr);

// time
long long					get_time_in_ms(void);
long long					get_rel_time(t_sim *sim);
long long					get_time_in_usec(void);
void						busy_sleep(long long usec);

// init cleanup
int							init_simulation(t_sim *sim, t_arguments *arg);
int							destroy_simulation(t_sim *sim);

// parser
long long					validate_num(long long n);
long long					validate_time(long long t);

t_arguments					*parser(int argc, char **argv);

// heap
int							has_heap_priority(t_dongle *dongle, t_coder *coder);
void						heap_pop(t_dongle *dongle);
void						heap_pop_coder(t_dongle *dongle, t_coder *coder);
void						heap_push(t_dongle *dongle, t_coder *coder,
								t_sim *sim);
int							is_deadlock_case(t_sim *sim);

// dongle
void						lock_dongles(t_coder *coder);
void						unlock_dongles(t_coder *coder);
int							acquire_dongles(t_coder *coder, t_sim *sim);

// coder
int							get_compile(t_coder *coder);
int							has_finished(t_coder *coder);
int							has_burned(t_coder *coder);
void						push_coders(t_sim *sim);
void						action_coder(t_coder *coder);
void						*coder_routine(void *arg);

// thread
int							get_status(t_sim *sim);
void						set_status(t_sim *sim, int status);
void						*monitor_routine(void *arg);
int							launch_simulation(t_sim *sim);

#endif
