/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   surface_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 10:08:31 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:48:05 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*
** Color before lighting: a non-glowing texture pixel, else one of the
** two checker colors, else the plain object color.
*/
t_vec	surface_color(t_hit *hit)
{
	t_vec	c;

	if (!hit->obj->glow && tex_color(hit, &c))
		return (c);
	if (hit->obj->checker)
		return (checker_color(hit));
	return (hit->obj->color);
}

/*
** Bumped first (needs the outward normal), then flipped to face the
** incoming ray, so the back of a plane or the inside of a cylinder is lit.
*/
t_vec	surface_normal(t_hit *hit, t_ray r)
{
	t_vec	n;

	n = obj_normal(hit->obj, hit->point);
	n = bump_normal(hit, n);
	if (vec_dot(n, r.dir) > 0)
		n = vec_scale(n, -1);
	return (n);
}
