/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 11:39:39 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 13:05:30 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static t_coder	*gen_coders(t_sim *sim, t_arguments *arg)
{
	t_coder	*coders;
	int		i;

	coders = malloc(sizeof(t_coder) * (arg->number_of_coders));
	if (!coders)
		return (NULL);
	i = 0;
	while (i < arg->number_of_coders)
	{
		coders[i].id = i + 1;
		coders[i].first = NULL;
		coders[i].second = NULL;
		coders[i].compile_count = 0;
		coders[i].last_compile_start = 0;
		coders[i].deadline = arg->burnout;
		coders[i].thread = 0;
		coders[i].sim = sim;
		pthread_mutex_init(&coders[i].coder_mutex, NULL);
		i++;
	}
	return (coders);
}

static t_dongle	*gen_dongles(t_sim *sim, t_arguments *arg)
{
	t_dongle	*dongles;
	int			i;

	(void)sim;
	dongles = malloc(sizeof(t_dongle) * (arg->number_of_coders));
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < arg->number_of_coders)
	{
		dongles[i].id = i;
		dongles[i].is_held = FALSE;
		dongles[i].available_at = 0;
		dongles[i].heap[0] = NULL;
		dongles[i].heap[1] = NULL;
		pthread_mutex_init(&dongles[i].heap_mutex, NULL);
		i++;
	}
	return (dongles);
}

static void	init_helper(t_sim *sim)
{
	pthread_mutex_init(&sim->print_mutex, NULL);
	pthread_mutex_init(&sim->time_mutex, NULL);
	pthread_mutex_init(&sim->sim_mutex, NULL);
	pthread_cond_init(&sim->sim_cond, NULL);
	pthread_mutex_init(&sim->table_mutex, NULL);
	pthread_cond_init(&sim->table_cond, NULL);
}

int	init_simulation(t_sim *sim, t_arguments *arg)
{
	int	i;

	sim->arg = arg;
	init_helper(sim);
	sim->start_ms = get_time_in_ms();
	sim->status = PAUSED;
	sim->coders = gen_coders(sim, arg);
	sim->dongles = gen_dongles(sim, arg);
	if (!sim->coders || !sim->dongles)
	{
		destroy_simulation(sim);
		return (FAIL);
	}
	i = 0;
	while (i < arg->number_of_coders)
	{
		sim->coders[i].first = &sim->dongles[i];
		sim->coders[i].second = &sim->dongles[(i + 1) % arg->number_of_coders];
		i++;
	}
	push_coders(sim);
	return (SUCCESS);
}
