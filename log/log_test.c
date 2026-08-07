/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log_test.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/03 11:58:06 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 11:55:44 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	log_text(t_sim *sim, int hide_time, char *s, int color)
{
	char *col;

	if (!s | !TEST)
		return ;
	if (color == FAIL)
		col = COLOR_BRIGHT_RED;
	else if (color == SUCCESS)
		col = COLOR_BRIGHT_GREEN;
	else
		col = COLOR_BRIGHT_YELLOW;
	if (hide_time)
	{
		pthread_mutex_lock(&sim->print_mutex);
		printf("%s", col);
		printf("%s\n", s);
		printf("%s", COLOR_RESET);
		pthread_mutex_unlock(&sim->print_mutex);
		return ;
	}
	pthread_mutex_lock(&sim->print_mutex);
	printf("%s", col);
	printf("%lld %s\n", get_rel_time(sim), s);
	printf("%s", COLOR_RESET);
	pthread_mutex_unlock(&sim->print_mutex);
}

void	print_arguments(t_sim *sim, t_arguments *arguments)
{
	if (!TEST)
		return ;
	pthread_mutex_lock(&sim->print_mutex);
	printf("%s", COLOR_BRIGHT_BLUE);
	printf("*** arguments ***\n");
	printf("[ coders: %d ] - ", arguments->number_of_coders);
	printf("[ burnout: %ld ] - ", arguments->burnout);
	printf("[ compile: %ld ] - ", arguments->compile);
	printf("[ debug: %ld ] - ", arguments->debug);
	printf("[ refactor: %ld ] - ", arguments->refactor);
	printf("[ compiles_required: %d ] - ", arguments->compiles_required);
	printf("[ cooldown: %ld ] - ", arguments->cooldown);
	printf("[ use_edf: %d ]\n", arguments->use_edf);
	printf("*** ***\n");
	printf("%s", COLOR_RESET);
	pthread_mutex_unlock(&sim->print_mutex);
}

void	show_dongle(t_sim *sim, t_dongle *dongle)
{
	if (!TEST)
		return ;
	if (!dongle)
	{
		pthread_mutex_lock(&sim->print_mutex);
		printf("%s", COLOR_RED);
		printf("[ERROR] No dongle.\n");
		printf("%s", COLOR_RESET);
		pthread_mutex_unlock(&sim->print_mutex);
		return ;
	}
	pthread_mutex_lock(&sim->print_mutex);
	printf("%s", COLOR_YELLOW);
	printf("> Dongle #%.2d ( available_at: %lld ms ) - [ is_held: (%d)]\n",
		dongle->id, dongle->available_at, dongle->is_held);
	printf("%s", COLOR_RESET);
	pthread_mutex_unlock(&sim->print_mutex);
}

void	show_coder(t_coder *coder, pthread_mutex_t *print_mutex)
{
	long long deadline;
	if (!TEST)
		return ;
	if (!coder)
	{
		pthread_mutex_lock(print_mutex);
		printf("%s", COLOR_RED);
		printf("[ERROR] No coder.\n");
		printf("%s", COLOR_RESET);
		pthread_mutex_unlock(print_mutex);
		return ;
	}
	pthread_mutex_lock(print_mutex);
	printf("%s", COLOR_BRIGHT_YELLOW);
	printf("- Coder ID-%d ( %d compiles) - ", coder->id,
		coder->compile_count);
	printf("[ first: (%d) %p | second: (%d) %p ]", coder->first->id,
		coder->first, coder->second->id, coder->second);
	deadline = coder->last_compile_start + coder->sim->arg->burnout;
	printf(" - { last: %lld ms } { deadline: %lld ms }\n",
		coder->last_compile_start, deadline);
	printf("%s", COLOR_RESET);
	pthread_mutex_unlock(print_mutex);
}

void	print_coders(t_sim *sim)
{
	int	i;

	if (!TEST)
		return ;
	if (!sim | !sim->coders)
	{
		pthread_mutex_lock(&sim->print_mutex);
		printf("%s", COLOR_RED);
		printf("[ERROR] No coders.\n");
		printf("%s", COLOR_RESET);
		pthread_mutex_unlock(&sim->print_mutex);
		return ;
	}
	i = 0;
	while (i < sim->arg->number_of_coders)
	{
		show_coder(&sim->coders[i], &sim->print_mutex);
		i++;
	}
}
