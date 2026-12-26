/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 22:48:49 by christoffer       #+#    #+#             */
/*   Updated: 2026/12/26 22:57:05 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

# include <pthread.h>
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
	pthread_mutex_t			time_mutex;
	pthread_mutex_t			sim_mutex;
	pthread_cond_t			sim_cond;
	pthread_mutex_t			table_mutex;
	pthread_cond_t			table_cond;
	t_coder					*coders;
	t_dongle				*dongles;
};

#endif
