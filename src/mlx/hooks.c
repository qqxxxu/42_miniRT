/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 20:11:57 by qixu              #+#    #+#             */
/*   Updated: 2026/10/12 13:27:30 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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
