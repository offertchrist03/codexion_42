/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setter_getter.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 10:47:00 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 11:56:52 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	get_status(t_sim *sim)
{
	int	status;

	if (!sim)
		return (STOPPED);
	pthread_mutex_lock(&sim->sim_mutex);
	status = sim->status;
	pthread_mutex_unlock(&sim->sim_mutex);
	return (status);
}

void set_status(t_sim *sim, int status)
{
    pthread_mutex_lock(&sim->sim_mutex);
    sim->status = status;
    pthread_mutex_unlock(&sim->sim_mutex);
    if (status == STOPPED)
    {
        pthread_mutex_lock(&sim->table_mutex);
        pthread_cond_broadcast(&sim->table_cond);
        pthread_mutex_unlock(&sim->table_mutex);
    }
}
