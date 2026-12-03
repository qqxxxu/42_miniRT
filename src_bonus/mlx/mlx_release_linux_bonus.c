/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_release_linux_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 19:21:42 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 14:19:53 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

void	mlx_release(t_rt *rt)
{
	if (!rt->mlx)
		return ;
	mlx_destroy_display(rt->mlx);
	free(rt->mlx);
	rt->mlx = NULL;
}
