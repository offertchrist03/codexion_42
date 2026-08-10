/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 15:02:37 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/09 09:09:03 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	check_burnout(t_sim *sim)
{
	t_coder	*coders;
	int		i;

	i = 0;
	coders = sim->coders;
	while (i < sim->arg->number_of_coders)
	{
		if (has_burned(&coders[i]) == TRUE && has_finished(&coders[i]) == FALSE)
		{
			log_coder(&coders[i], BURNOUT);
			set_status(sim, STOPPED);
			log_text(sim, 1, "OUPS ! Burned", FAIL);
			return (TRUE);
		}
		i++;
	}
	return (FALSE);
}

int	check_finished(t_sim *sim)
{
	t_coder	*coders;
	int		i;

	i = 0;
	coders = sim->coders;
	while (i < sim->arg->number_of_coders)
	{
		if (has_finished(&coders[i]) == FALSE)
			return (FALSE);
		i++;
	}
	set_status(sim, STOPPED);
	log_text(sim, 1, "Everybody has finished", SUCCESS);
	return (TRUE);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	pthread_mutex_lock(&sim->sim_mutex);
	sim->status = RUNNING;
	pthread_cond_broadcast(&sim->sim_cond);
	pthread_mutex_unlock(&sim->sim_mutex);
	log_text(sim, 1, "You can pass !", SUCCESS);
	if (TEST)
		busy_sleep(MS_IN_US * MS_IN_US);
	sim->start_ms = get_time_in_ms();
	while (get_status(sim) == RUNNING)
	{
		if (check_finished(sim) == TRUE)
			break ;
		if (check_burnout(sim) == TRUE)
			break ;
		busy_sleep(MS_IN_US);
	}
	return (NULL);
}
