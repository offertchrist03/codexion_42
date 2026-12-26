/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 16:37:22 by christoffer       #+#    #+#             */
/*   Updated: 2026/12/26 22:59:19 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "colors.h"
# include "constant.h"
# include "struct.h"
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

// log
void		log_coder(t_coder *coder, char *s);
void		log_error(int show_usage, const char *s);

void		log_text(t_sim *sim, int hide_time, char *s, int color);
void		show_dongle(t_sim *sim, t_dongle *dongle);
void		show_coder(t_coder *coder, pthread_mutex_t *print_mutex);
void		print_coders(t_sim *sim);
void		print_arguments(t_sim *sim, t_arguments *arguments);

// utils
int			is_numeric(char *s);
long long	ft_atol(const char *nptr);

// time
long long	get_time_in_ms(void);
long long	get_rel_time(t_sim *sim);
long long	get_time_in_usec(void);
void		busy_sleep(long long usec);

// init cleanup
int			init_simulation(t_sim *sim, t_arguments *arg);
int			destroy_simulation(t_sim *sim);

// parser
long long	validate_num(long long n);
long long	validate_time(long long t);

t_arguments	*parser(int argc, char **argv);

// heap
int			has_heap_priority(t_dongle *dongle, t_coder *coder);
void		heap_pop(t_dongle *dongle);
void		heap_pop_coder(t_dongle *dongle, t_coder *coder);
void		heap_push(t_dongle *dongle, t_coder *coder, t_sim *sim);
int			is_deadlock_case(t_sim *sim);

// dongle
void		lock_dongles(t_coder *coder);
void		unlock_dongles(t_coder *coder);
int			acquire_dongles(t_coder *coder, t_sim *sim);

// coder
int			get_deadline(t_coder *coder);
int			has_finished(t_coder *coder);
int			has_burned(t_coder *coder);
void		push_coders(t_sim *sim);
void		action_coder(t_coder *coder);
void		*coder_routine(void *arg);

// thread
int			get_status(t_sim *sim);
void		set_status(t_sim *sim, int status);
void		*monitor_routine(void *arg);
int			launch_simulation(t_sim *sim);

// animation
void		slide_text(int width, char *s, int count, long long usec);

#endif
