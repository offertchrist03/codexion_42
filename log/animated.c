/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animated.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: christoffert <christoffert@student.42antana+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 09:10:19 by christoffer       #+#    #+#             */
/*   Updated: 2026/08/10 17:46:34 by christoffert     ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static int ft_strlen(char *s)
{
	int i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

static void ft_charset(char **s, char c, int size)
{
	char *str;
	int i;

	str = *s;
	i = 0;
	while (i < size)
	{
		str[i] = c;
		i++;
	}
	str[i] = '\0';
}

static void loop_filler(char *s, char *filled, int *i, int *idx)
{
	while (s[*idx])
	{
		filled[*i] = s[*idx];
		(*i)++;
		(*idx)++;
	}
}

static char *filler(int width, int index, char *s, char c, int pad)
{
	char *filled;
	int i;
	int idx;

	filled = malloc((width + 1) * sizeof(char));
	if (!filled)
		return (NULL);
	ft_charset(&filled, c, width);
	i = 0;
	idx = index;
	while (i < (pad))
		i++;
	loop_filler(s, filled, &i, &idx);
	while (pad <= 0 && index > 0)
	{
		filled[width - 1] = s[index - 1];
		width--;
		index--;
	}
	printf("%s", OS_CLEAR);
	printf("%s\n", filled);
	free(filled);
	return (NULL);
}

void	slide_text(int width, char *s, int count, long long usec)
{
	int end;
	int i;
	int slen;
	int pad = 0;

	i = 0;
	slen = ft_strlen(s);
	end = 0;
	while (end != count)
	{
		filler(width, i, s, '.', pad);
		usleep(usec);
		if (pad > 0)
		{
			i--;
			pad--;
		}
		i++;
		if (i == slen)
		{
			i = 0;
			pad = width - slen;
			end++;
		}
	}
}
