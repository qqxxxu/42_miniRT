/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 10:08:35 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:48:22 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/* one ray per pixel: background is black when nothing is hit */
void	render(t_rt *rt)
{
	int		x;
	int		y;
	t_ray	r;
	t_hit	hit;
	t_vec	color;

	camera_setup(&rt->scene.cam);
	y = -1;
	while (++y < HEIGHT)
	{
		x = -1;
		while (++x < WIDTH)
		{
			r = camera_ray(&rt->scene.cam, x, y);
			color = vec(0, 0, 0);
			if (hit_scene(&rt->scene, r, &hit))
				color = shade(&rt->scene, &hit, r);
			put_pixel(&rt->img, x, y, color);
		}
	}
	mlx_put_image_to_window(rt->mlx, rt->win, rt->img.ptr, 0, 0);
}
