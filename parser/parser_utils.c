/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 10:50:28 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/08 10:58:15 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long long validate_num(long long n)
{
	if (n < 0)
		return (-1);
	if (n > 2147483647)
		return (-1);
	return (n);
}

long long validate_time(long long t)
{
	if (t < MIN_TIME || t > MAX_TIME)
		return (-1);
	return (t);
}
