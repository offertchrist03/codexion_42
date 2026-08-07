/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 15:07:23 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 14:09:07 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	has_heap_priority(t_dongle *dongle, t_coder *coder)
{
	int	status;

	pthread_mutex_lock(&dongle->heap_mutex);
	if (dongle->heap[0] == NULL)
		status = TRUE;
	else
	{
		if (dongle->heap[0]->id == coder->id)
			status = TRUE;
		else
			status = FALSE;
	}
	pthread_mutex_unlock(&dongle->heap_mutex);
	return (status);
}

void	heap_pop(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->heap_mutex);
	dongle->heap[0] = dongle->heap[1];
	dongle->heap[1] = NULL;
	pthread_mutex_unlock(&dongle->heap_mutex);
}

void	heap_pop_coder(t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->heap_mutex);
	if (dongle->heap[0] == NULL)
	{
		pthread_mutex_unlock(&dongle->heap_mutex);
		return ;
	}
	else if (dongle->heap[0]->id == coder->id)
	{
		dongle->heap[0] = dongle->heap[1];
		dongle->heap[1] = NULL;
	}
	else if (dongle->heap[1] != NULL && dongle->heap[1]->id == coder->id)
		dongle->heap[1] = NULL;
	pthread_mutex_unlock(&dongle->heap_mutex);
}

void	heap_push(t_dongle *dongle, t_coder *coder, t_sim *sim)
{
	pthread_mutex_lock(&dongle->heap_mutex);
	if (dongle->heap[0] == NULL)
	{
		dongle->heap[0] = coder;
		pthread_mutex_unlock(&dongle->heap_mutex);
		return ;
	}
	if (sim->arg->use_edf == 0)
		dongle->heap[1] = coder;
	else
	{
		if (coder->deadline <= dongle->heap[0]->deadline)
		{
			if (coder->deadline == dongle->heap[0]->deadline == coder->id < dongle->heap[0]->id)
			{
				dongle->heap[1] = dongle->heap[0];
				dongle->heap[0] = coder;
			}
			else
				dongle->heap[1] = coder;
		}
		else
			dongle->heap[1] = coder;
	}
	pthread_mutex_unlock(&dongle->heap_mutex);
}
