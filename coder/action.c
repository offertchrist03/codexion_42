/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 11:31:24 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 11:56:09 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	action_compile(t_coder *coder, t_sim *sim)
{
	log_coder(coder, COMPILE);
	pthread_mutex_lock(&coder->coder_mutex);
	coder->last_compile_start = get_rel_time(sim);
	coder->deadline = coder->last_compile_start + sim->arg->burnout;
	pthread_mutex_unlock(&coder->coder_mutex);
	busy_sleep(sim->arg->compile * 1000);
}

static void	action_debug(t_coder *coder, t_sim *sim)
{
	log_coder(coder, DEBUG);
	busy_sleep(sim->arg->debug * 1000);
}

static void	action_refactor(t_coder *coder, t_sim *sim)
{
	log_coder(coder, REFACTOR);
	busy_sleep(sim->arg->refactor * 1000);
	pthread_mutex_lock(&coder->coder_mutex);
	coder->compile_count += 1;
	pthread_mutex_unlock(&coder->coder_mutex);
}

void release_dongles(t_coder *coder, t_sim *sim)
{
    pthread_mutex_lock(&sim->table_mutex);
    coder->first->is_held = FALSE;
    coder->first->available_at = get_rel_time(sim) + sim->arg->cooldown;
    coder->second->is_held = FALSE;
    coder->second->available_at = get_rel_time(sim) + sim->arg->cooldown;
    pthread_cond_broadcast(&sim->table_cond);
    pthread_mutex_unlock(&sim->table_mutex);
}

void	action_coder(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	action_compile(coder, sim);
	release_dongles(coder, sim);
	action_debug(coder, sim);
	action_refactor(coder, sim);
}
