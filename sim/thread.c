/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 14:53:59 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 12:04:28 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int launch_simulation(t_sim *sim)
{
	int i;
	t_coder *coders;

	pthread_create(&sim->monitor_thread, NULL, monitor_routine, sim);
	coders = sim->coders;
	i = 0;
	while (i < sim->arg->number_of_coders)
	{
		pthread_create(&coders[i].thread, NULL,
			coder_routine, &coders[i]);
		i++;
	}
	pthread_join(sim->monitor_thread, NULL);
	i = 0;
	while (i < sim->arg->number_of_coders)
	{
		pthread_join(coders[i].thread, NULL);
		i++;
	}
	return (SUCCESS);
}
