/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   deadlock.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 17:40:06 by gtourdia          #+#    #+#             */
/*   Updated: 2026/08/07 11:15:02 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	is_deadlock_case(t_sim *sim)
{
	int	i;
	int count;

	i = 0;
	count = 0;
	while (i < sim->arg->number_of_coders)
	{
		if (has_heap_priority(sim->coders[i].first, &sim->coders[i]))
			count++;
		i++;
	}
	if (count == sim->arg->number_of_coders)
		return (TRUE);
	return (FALSE);
}
