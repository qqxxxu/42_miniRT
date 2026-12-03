/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:11:57 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 14:20:03 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	close_hook(t_rt *rt)
{
	destroy_rt(rt);
	exit(0);
	return (0);
}

int	key_hook(int key, t_rt *rt)
{
	if (key == KEY_ESC)
		close_hook(rt);
	return (0);
}

int	expose_hook(t_rt *rt)
{
	mlx_put_image_to_window(rt->mlx, rt->win, rt->img.ptr, 0, 0);
	return (0);
}
