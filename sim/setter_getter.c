/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setter_getter.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 10:47:00 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 12:14:23 by christoffert     ###   ########.fr       */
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

void	set_status(t_sim *sim, int status)
{
	if (!sim)
		return ;
	pthread_mutex_lock(&sim->sim_mutex);
	sim->status = status;
	pthread_mutex_unlock(&sim->sim_mutex);
}
