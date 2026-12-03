/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_window.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 15:37:51 by qixu              #+#    #+#             */
/*   Updated: 2026/10/10 22:11:20 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	init_mlx(t_rt *rt)
{
	rt->mlx = mlx_init();
	if (!rt->mlx)
		return (1);
	rt->win = mlx_new_window(rt->mlx, WIDTH, HEIGHT, "miniRT");
	if (!rt->win)
		return (1);
	rt->img.ptr = mlx_new_image(rt->mlx, WIDTH, HEIGHT);
	if (!rt->img.ptr)
		return (1);
	rt->img.addr = mlx_get_data_addr(rt->img.ptr, &rt->img.bpp,
			&rt->img.line_len, &rt->img.endian);
	if (!rt->img.addr)
		return (1);
	return (0);
}
