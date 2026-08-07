/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 11:39:41 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 16:36:06 by christoffert     ###   ########.fr       */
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

	while (get_compile(coder) < sim->arg->number_of_coders
			&& get_status(sim) == RUNNING)
	{
		if (sim->arg->number_of_coders == 1)
		{
			log_coder(coder, TAKE_DONGLE);
			busy_sleep((sim->arg->burnout + 3000) * MS_IN_US);
			break;
		}
		if (acquire_dongles(coder, sim) == FAIL)
			break;
		action_coder(coder);
		heap_push(coder->first, coder, sim);
		heap_push(coder->second, coder, sim);
	}

	return (NULL);
}
