/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 10:38:51 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:48:19 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

void	camera_setup(t_camera *cam)
{
	t_vec	world_up;

	cam->dir = vec_norm(cam->dir);
	world_up = vec(0, 1, 0);
	if (fabs(cam->dir.y) > 1 - EPSILON)
		world_up = vec(0, 0, -cam->dir.y);
	cam->right = vec_norm(vec_cross(world_up, cam->dir));
	cam->up = vec_norm(vec_cross(cam->dir, cam->right));
	cam->half_w = tan((cam->fov * M_PI / 180) / 2);
	cam->half_h = cam->half_w * HEIGHT / WIDTH;
}

t_ray	camera_ray(t_camera *cam, int x, int y)
{
	double	u;
	double	v;
	t_ray	r;

	u = ((x + 0.5) / WIDTH * 2 - 1) * cam->half_w;
	v = (1 - (y + 0.5) / HEIGHT * 2) * cam->half_h;
	r.orig = cam->pos;
	r.dir = vec_add(cam->dir, vec_scale(cam->right, u));
	r.dir = vec_add(r.dir, vec_scale(cam->up, v));
	r.dir = vec_norm(r.dir);
	return (r);
}
