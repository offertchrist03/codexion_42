/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 12:24:43 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 16:11:13 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	acquire_dongles(t_coder *coder, t_sim *sim)
{
	while (get_status(sim) == RUNNING)
	{
		lock_dongles(coder);
		if (coder->first->is_held == FALSE
			&& coder->second->is_held == FALSE
			&& has_heap_priority(coder->first, coder)
			&& has_heap_priority(coder->second, coder)
			&& coder->first->available_at <= get_rel_time(sim)
			&& coder->second->available_at <= get_rel_time(sim)
			&& has_finished(coder) == FALSE
		)
		{
			log_coder(coder, TAKE_DONGLE);
			log_coder(coder, TAKE_DONGLE);
			coder->second->is_held = TRUE;
			coder->first->is_held = TRUE;
			heap_pop(coder->first);
			heap_pop(coder->second);
			unlock_dongles(coder);
			return (SUCCESS);
		}
		unlock_dongles(coder);
		busy_sleep(MS_IN_US);
	}
	return (FAIL);
}
