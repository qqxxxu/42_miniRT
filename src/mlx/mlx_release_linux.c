/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_release_linux.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 19:21:42 by qixu              #+#    #+#             */
/*   Updated: 2026/10/11 19:36:50 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	mlx_release(t_rt *rt)
{
	if (!rt->mlx)
		return ;
	mlx_destroy_display(rt->mlx);
	free(rt->mlx);
	rt->mlx = NULL;
}
