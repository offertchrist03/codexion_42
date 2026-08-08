/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   deadlock.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 12:38:02 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 12:38:04 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	is_deadlock_case(t_sim *sim)
{
	int	i;
	int	count;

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
