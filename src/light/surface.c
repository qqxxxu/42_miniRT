/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   surface.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 10:08:31 by kexu              #+#    #+#             */
/*   Updated: 2026/10/23 00:12:28 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/* mandatory: plain object color (bonus: checkerboard goes here) */
t_vec	surface_color(t_hit *hit)
{
	return (hit->obj->color);
}

/*
** Normal flipped to face the incoming ray, so the back of a plane or the
** inside of a cylinder is lit like the front (bonus: bump map goes here).
*/
t_vec	surface_normal(t_hit *hit, t_ray r)
{
	t_vec	n;

	n = obj_normal(hit->obj, hit->point);
	if (vec_dot(n, r.dir) > 0)
		n = vec_scale(n, -1);
	return (n);
}
