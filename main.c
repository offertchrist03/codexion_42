/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 14:12:25 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/10 17:49:11 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include "constant.h"

int	main(int argc, char **argv)
{
	t_sim		sim;
	t_arguments	*args;

	args = parser(argc, argv);
	if (!args)
		log_error(1, "Invalid arguments.");
	if (!init_simulation(&sim, args))
		log_error(1, "Error during init simulation.");
	if (TEST)
	{
		slide_text(40, "CODEXION", 3, MS_IN_US * 100);
		printf("%s", OS_CLEAR);
	}
	print_arguments(&sim, args);
	launch_simulation(&sim);
	print_coders(&sim);
	destroy_simulation(&sim);
	return (NONE);
}
