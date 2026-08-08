/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 12:24:43 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 12:40:41 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static int can_take(t_coder *coder, t_sim *sim)
{
    if (coder->first == coder->second)          // n == 1: physically one dongle
        return (FALSE);                          // can never compile -> will burn out
    if (coder->first->is_held || coder->second->is_held)
        return (FALSE);
    if (!has_heap_priority(coder->first, coder)
        || !has_heap_priority(coder->second, coder))
        return (FALSE);
    if (coder->first->available_at > get_rel_time(sim)
        || coder->second->available_at > get_rel_time(sim))
        return (FALSE);
    return (TRUE);
}

static void build_deadline(struct timespec *ts, t_coder *coder, t_sim *sim)
{
    long long	now_rel;
    long long	wait_rel;
    long long	target_ms;
	int			cap;

	cap = 20;
    now_rel = get_rel_time(sim);
    wait_rel = coder->first->available_at;
    if (coder->second->available_at > wait_rel)
        wait_rel = coder->second->available_at;
    if (wait_rel < now_rel || wait_rel - now_rel > cap)
        wait_rel = now_rel + cap;
    target_ms = sim->start_ms + wait_rel;
    ts->tv_sec = target_ms / 1000;
    ts->tv_nsec = (target_ms % 1000) * 1000000;
}

int acquire_dongles(t_coder *coder, t_sim *sim)
{
    struct timespec ts;

    while (get_status(sim) == RUNNING && has_finished(coder) == FALSE)
    {
        pthread_mutex_lock(&sim->table_mutex);
        if (can_take(coder, sim))
        {
            log_coder(coder, TAKE_DONGLE);
            log_coder(coder, TAKE_DONGLE);
            coder->first->is_held = TRUE;
            coder->second->is_held = TRUE;
            heap_pop(coder->first);
            heap_pop(coder->second);
            pthread_cond_broadcast(&sim->table_cond);
            pthread_mutex_unlock(&sim->table_mutex);
            return (SUCCESS);
        }
        build_deadline(&ts, coder, sim);
        pthread_cond_timedwait(&sim->table_cond, &sim->table_mutex, &ts);
        pthread_mutex_unlock(&sim->table_mutex);
    }
    return (FAIL);
}
