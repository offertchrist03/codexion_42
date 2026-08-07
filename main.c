/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 14:12:25 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/07 10:59:15 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim		sim;
	t_arguments	*args;

	args = parser(argc, argv);
	if (!args)
		log_error(1, "Invalid arguments.");
	if (!init_simulation(&sim, args))
		log_error(1, "Error during init simulation.");
	print_arguments(&sim, args);
	print_coders(&sim);
	destroy_simulation(&sim);
	return (NONE);
}
