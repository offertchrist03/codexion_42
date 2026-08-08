/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 14:36:22 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 11:04:06 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	invalid_args(int err)
{
	char	*s;

	s = NULL;
	if (err == -1)
		s = ("number_of_coders: should >= 2 [1]\n"
				"compiles_required: should >= 1 [6]\n");
	else if (err == -10)
		s = "number_of_coders: should >= 2 [1]\n";
	else if (err == -11)
		s = "compiles_required: should >= 1 [6]\n";
	else if (err == -2)
		s = "Time must be valid (in ms) [2-5, 7]]\n";
	else if (err == -3)
		s = "For scheduler, choose: fifo or edf [8]\n";
	else if (err == -4)
		s = "Macros error";
	else
		s = "Invalid arguments\n";
	log_error(1, s);
}

static int	is_args_valid(t_arguments **args)
{
	int	valid;

	valid = 1;
	if (!args || !(*args))
		valid = 0;
	if ((*args)->number_of_coders < 1 && (*args)->compiles_required < 1)
		valid = -1;
	else if ((*args)->number_of_coders < 1)
		valid = -10;
	else if ((*args)->compiles_required < 1)
		valid = -11;
	if ((*args)->burnout < MIN_TIME || (*args)->compile < MIN_TIME
		|| (*args)->debug < MIN_TIME || (*args)->refactor < MIN_TIME
		|| (*args)->cooldown < MIN_TIME)
		valid = -2;
	if ((*args)->use_edf == -1)
		valid = -3;
	if (MIN_TIME < 0)
		valid = -4;
	if (valid != 1)
	{
		free((*args));
		invalid_args(valid);
	}
	return (valid);
}

static int	is_all_numercic(char **argv)
{
	int	i;

	i = 1;
	while (i < 8)
	{
		if (!is_numeric(argv[i]))
			return (FALSE);
		i++;
	}
	return (TRUE);
}

t_arguments	*parser(int argc, char **argv)
{
	t_arguments	*args;

	if (argc != 9)
		log_error(1, NULL);
	args = malloc(sizeof(t_arguments));
	if (!args || !is_all_numercic(argv))
		return (NULL);
	args->number_of_coders = validate_num(ft_atol(argv[1]));
	args->burnout = validate_time(ft_atol(argv[2]));
	args->compile = validate_time(ft_atol(argv[3]));
	args->debug = validate_time(ft_atol(argv[4]));
	args->refactor = validate_time(ft_atol(argv[5]));
	args->compiles_required = validate_num(ft_atol(argv[6]));
	args->cooldown = validate_time(ft_atol(argv[7]));
	if (strcmp(argv[8], "edf") == 0)
		args->use_edf = 1;
	else if (strcmp(argv[8], "fifo") == 0)
		args->use_edf = 0;
	else
		args->use_edf = -1;
	if (is_args_valid(&args) == 0)
		return (NULL);
	return (args);
}
