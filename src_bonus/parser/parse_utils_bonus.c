/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 16:25:46 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 14:19:08 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static int	read_fraction(char *str, int *i, double *res)
{
	double	scale;
	int		got_digit;

	got_digit = 0;
	scale = 0.1;
	(*i)++;
	while (ft_isdigit(str[*i]))
	{
		*res = (str[*i] - '0') * scale + *res;
		scale /= 10;
		(*i)++;
		got_digit = 1;
	}
	return (got_digit);
}

static int	read_integer(char *str, int *i, double *res)
{
	int	got_digit;

	got_digit = 0;
	while (ft_isdigit(str[*i]))
	{
		*res = *res * 10 + (str[*i] - '0');
		(*i)++;
		got_digit = 1;
	}
	return (got_digit);
}

/*
** check and store double
** |value| > VALUE_MAX is refused: too big for float precision (or inf)
*/
int	parse_double(char *str, double *d)
{
	int		i;
	int		sign;
	int		got_digit;
	double	res;

	if (!str)
		return (1);
	i = 0;
	sign = 1;
	res = 0;
	if (str[i] == '-')
		sign = -1;
	if (str[i] == '+' || str[i] == '-')
		i++;
	got_digit = read_integer(str, &i, &res);
	if (str[i] == '.' && read_fraction(str, &i, &res))
		got_digit = 1;
	if (got_digit == 0 || str[i] != '\0' || res > VALUE_MAX)
		return (1);
	*d = res * sign;
	return (0);
}
