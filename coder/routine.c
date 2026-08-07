/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 11:39:41 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 14:17:00 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"
#include <pthread.h>

void *coder_routine(void *arg)
{
	t_coder *coder;
	t_sim *sim;

	coder = (t_coder *)arg;
	sim = coder->sim;

	pthread_mutex_lock(&sim->sim_mutex);
	while (sim->status == PAUSED)
		pthread_cond_wait(&sim->sim_cond, &sim->sim_mutex);
	pthread_mutex_unlock(&sim->sim_mutex);

	while (coder->compile_count < sim->arg->number_of_coders
			&& sim->status == RUNNING)
	{
		if (sim->arg->number_of_coders == 1)
			busy_sleep((sim->arg->burnout + 3000) * 1000);
		if (acquire_dongles(coder, sim) == FAIL)
			break;
		action_coder(coder);
		heap_push(coder->first, coder, sim);
		heap_push(coder->second, coder, sim);
	}

	return (NULL);
}
