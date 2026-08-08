/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/10 09:54:27 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 11:59:34 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static int	destroy_coders(t_coder **coders, int n)
{
	int	i;

	if (!coders || !(*coders))
		return (FAIL);
	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&(*coders)[i].coder_mutex);
		(*coders)[i].first = NULL;
		(*coders)[i].second = NULL;
		(*coders)[i].sim = NULL;
		i++;
	}
	free((*coders));
	*coders = NULL;
	return (SUCCESS);
}

static int	destroy_dongles(t_dongle **dongles, int n)
{
	int	i;

	if (!dongles || !(*dongles))
		return (FAIL);
	i = 0;
	while (i < n)
	{
		(*dongles)[i].is_held = FALSE;
		(*dongles)[i].heap[0] = NULL;
		(*dongles)[i].heap[1] = NULL;
		pthread_mutex_destroy(&(*dongles)[i].heap_mutex);
		i++;
	}
	free((*dongles));
	*dongles = NULL;
	return (SUCCESS);
}

int	destroy_simulation(t_sim *sim)
{
	if (!sim)
		return (FAIL);
	pthread_mutex_destroy(&sim->print_mutex);
	pthread_mutex_destroy(&sim->time_mutex);
	pthread_mutex_destroy(&sim->sim_mutex);
	pthread_cond_destroy(&sim->sim_cond);
	pthread_mutex_destroy(&sim->table_mutex);
	pthread_cond_destroy(&sim->table_cond);
	if (sim->coders)
		destroy_coders(&sim->coders, sim->arg->number_of_coders);
	if (sim->dongles)
		destroy_dongles(&sim->dongles, sim->arg->number_of_coders);
	if (sim->arg)
	{
		free(sim->arg);
		sim->arg = NULL;
	}
	return (SUCCESS);
}
