/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_helper.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 13:36:13 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 16:25:51 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"
#include <pthread.h>

void	push_coders(t_sim *sim)
{
	t_coder	*coders;
	int		i;

	coders = sim->coders;
	i = 0;
	while (i < sim->arg->number_of_coders)
	{
		if (coders[i].id % 2 != 0)
		{
			heap_push(coders[i].first, &coders[i], sim);
			heap_push(coders[i].second, &coders[i], sim);
		}
		i++;
	}
	i = 0;
	while (i < sim->arg->number_of_coders)
	{
		if (coders[i].id % 2 == 0)
		{
			heap_push(coders[i].first, &coders[i], sim);
			heap_push(coders[i].second, &coders[i], sim);
		}
		i++;
	}
	return ;
}

int	has_finished(t_coder *coder)
{
	int	finish;

	finish = FALSE;
	pthread_mutex_lock(&coder->coder_mutex);
	if (coder->compile_count >= coder->sim->arg->compiles_required)
		finish = TRUE;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (finish);
}

int	has_burned(t_coder *coder)
{
	int	burned;

	burned = FALSE;
	pthread_mutex_lock(&coder->coder_mutex);
	if (get_rel_time(coder->sim) >= coder->deadline)
		burned = TRUE;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (burned);
}

int	get_compile(t_coder *coder)
{
	int	compile;

	compile = 0;
	pthread_mutex_lock(&coder->coder_mutex);
	compile = coder->compile_count;
	pthread_mutex_unlock(&coder->coder_mutex);
	return (compile);
}
