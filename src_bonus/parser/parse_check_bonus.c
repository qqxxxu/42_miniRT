/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_check_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 20:18:20 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 14:19:39 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/* 0: ok, 1: not ok */
/*include min&max*/
int	check_range(double num, double min, double max)
{
	if (num < min || num > max)
		return (1);
	return (0);
}

int	check_normalized(t_vec v)
{
	if (check_range(v.x, -1, 1) || check_range(v.y, -1, 1) || check_range(v.z,
			-1, 1))
		return (1);
	if (vec_len(v) < EPSILON)
		return (1);
	return (0);
}

int	parse_error(char *msg)
{
	ft_putendl_fd("Error", 2);
	if (msg)
		ft_putendl_fd(msg, 2);
	return (1);
}

void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

/*count num of elements in arr*/
int	count_tokens(char **arr)
{
	int	n;

	n = 0;
	if (!arr)
		return (0);
	while (arr[n])
		n++;
	return (n);
}
