/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lock_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 12:04:21 by gtourdia          #+#    #+#             */
/*   Updated: 2026/08/07 12:24:03 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	lock_dongles(t_coder *coder)
{
	if (coder->first->id % 2 == 0)
	{
		pthread_mutex_lock(&coder->first->dongle_mutex);
		pthread_mutex_lock(&coder->second->dongle_mutex);
	}
	else
	{
		pthread_mutex_lock(&coder->second->dongle_mutex);
		pthread_mutex_lock(&coder->first->dongle_mutex);
	}
}

void	unlock_dongles(t_coder *coder)
{
	if (coder->first->id % 2 == 0)
	{
		pthread_mutex_unlock(&coder->second->dongle_mutex);
		pthread_mutex_unlock(&coder->first->dongle_mutex);
	}
	else
	{
		pthread_mutex_unlock(&coder->first->dongle_mutex);
		pthread_mutex_unlock(&coder->second->dongle_mutex);
	}
}
