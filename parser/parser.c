/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 14:36:22 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 11:51:33 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	invalid_arg(int err)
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

static int	is_arg_valid(t_arguments **arg)
{
	int	valid;

	valid = 1;
	if (!arg || !(*arg))
		valid = 0;
	if ((*arg)->number_of_coders < 1 && (*arg)->compiles_required < 1)
		valid = -1;
	else if ((*arg)->number_of_coders < 1)
		valid = -10;
	else if ((*arg)->compiles_required < 1)
		valid = -11;
	if ((*arg)->burnout < MIN_TIME || (*arg)->compile < MIN_TIME
		|| (*arg)->debug < MIN_TIME || (*arg)->refactor < MIN_TIME
		|| (*arg)->cooldown < MIN_TIME)
		valid = -2;
	if ((*arg)->use_edf == -1)
		valid = -3;
	if (MIN_TIME < 0)
		valid = -4;
	if (valid != 1)
	{
		free((*arg));
		invalid_arg(valid);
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

static void	assign_values(t_arguments **arg, char **argv)
{
	(*arg)->number_of_coders = validate_num(ft_atol(argv[1]));
	(*arg)->burnout = validate_time(ft_atol(argv[2]));
	(*arg)->compile = validate_time(ft_atol(argv[3]));
	(*arg)->debug = validate_time(ft_atol(argv[4]));
	(*arg)->refactor = validate_time(ft_atol(argv[5]));
	(*arg)->compiles_required = validate_num(ft_atol(argv[6]));
	(*arg)->cooldown = validate_time(ft_atol(argv[7]));
	if (strcmp(argv[8], "edf") == 0)
		(*arg)->use_edf = 1;
	else if (strcmp(argv[8], "fifo") == 0)
		(*arg)->use_edf = 0;
	else
		(*arg)->use_edf = -1;
}

t_arguments	*parser(int argc, char **argv)
{
	t_arguments	*arg;

	if (argc != 9)
		log_error(1, NULL);
	arg = malloc(sizeof(t_arguments));
	if (!arg)
		return (NULL);
	if (!is_all_numercic(argv))
	{
		free(arg);
		return (NULL);
	}
	assign_values(&arg, argv);
	if (is_arg_valid(&arg) == 0)
		return (NULL);
	return (arg);
}
