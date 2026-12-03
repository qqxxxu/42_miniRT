/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_vec_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 16:20:17 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 14:19:04 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static int	count_char(char *str, char c)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (str[i])
	{
		if (str[i] == c)
			n++;
		i++;
	}
	return (n);
}

int	parse_vec(char *str, t_vec *v)
{
	char	**parts;

	if (!str || count_char(str, ',') != 2)
		return (1);
	parts = ft_split(str, ',');
	if (!parts)
		return (1);
	if (count_tokens(parts) != 3 || parse_double(parts[0], &v->x)
		|| parse_double(parts[1], &v->y) || parse_double(parts[2], &v->z))
	{
		free_split(parts);
		return (1);
	}
	free_split(parts);
	return (0);
}

/* only digits, 1 to 3 of them: "0" ~ "255" (range checked later) */
static int	is_color_part(char *s)
{
	int	i;

	i = 0;
	while (ft_isdigit(s[i]))
		i++;
	return (i > 0 && i <= 3 && s[i] == '\0');
}

/* R,G,B: integers in [0,255], stored as 0 ~ 1 */
int	parse_color(char *str, t_vec *c)
{
	char	**parts;
	int		ok;

	if (!str || count_char(str, ',') != 2)
		return (1);
	parts = ft_split(str, ',');
	if (!parts)
		return (1);
	ok = (count_tokens(parts) == 3 && is_color_part(parts[0])
			&& is_color_part(parts[1]) && is_color_part(parts[2]));
	free_split(parts);
	if (!ok || parse_vec(str, c))
		return (1);
	if (check_range(c->x, 0, 255) || check_range(c->y, 0, 255)
		|| check_range(c->z, 0, 255))
		return (1);
	c->x = c->x / 255;
	c->y = c->y / 255;
	c->z = c->z / 255;
	return (0);
}
