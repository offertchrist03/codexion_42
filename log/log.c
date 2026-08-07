/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 10:46:13 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 10:52:48 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	log_coder(t_coder *coder, char *s)
{
	int	stop;

	usleep(1);
	stop = 0;
	pthread_mutex_lock(&coder->sim->sim_mutex);
	if (coder->sim->status == STOPPED)
		stop = 1;
	pthread_mutex_unlock(&coder->sim->sim_mutex);
	if (stop == 1)
		return ;
	pthread_mutex_lock(&coder->sim->print_mutex);
	printf("%lld %i %s\n", get_rel_time(coder->sim), coder->id, s);
	pthread_mutex_unlock(&coder->sim->print_mutex);
	return ;
}

void	log_error(int show_usage, const char *s)
{
	if (show_usage > 0)
	{
		printf("%sError!%s\n", COLOR_BRIGHT_RED, COLOR_RESET);
		printf("Usage:\n./codexion ");
		printf("number_of_coders time_to_burnout time_to_compile ");
		printf("time_to_debug time_to_refactor number_of_compiles_required ");
		printf("dongle_cooldown scheduler(fifo/edf)\n");
	}
	if (s)
		printf("%s\n", s);
	exit(FAIL);
}
