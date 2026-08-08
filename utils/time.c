/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 10:38:55 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 12:43:17 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long long	get_time_in_ms(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

long long	get_rel_time(t_sim *sim)
{
	long	current_time;
	int		rel_time;

	current_time = get_time_in_ms();
	pthread_mutex_lock(&sim->time_mutex);
	rel_time = current_time - sim->start_ms;
	pthread_mutex_unlock(&sim->time_mutex);
	return (rel_time);
}

long long	get_time_in_usec(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)tv.tv_sec * 1000000 + tv.tv_usec);
}

void	busy_sleep(long long usec)
{
	long long	start;
	long long	remaining;

	start = get_time_in_usec();
	remaining = usec;
	while (remaining > 500)
	{
		if (remaining - 500 > 900000)
			usleep(900000);
		else
			usleep(remaining - 500);
		remaining = usec - (get_time_in_usec() - start);
	}
	while ((get_time_in_usec() - start) < usec)
		continue ;
}
