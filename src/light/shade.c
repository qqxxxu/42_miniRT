/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shade.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 10:08:24 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 10:08:25 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_vec	clamp_color(t_vec c)
{
	return (vec(fmin(c.x, 1), fmin(c.y, 1), fmin(c.z, 1)));
}

/*
** Lambert: brightness = cos(angle between normal and light direction).
** mandatory: the light is white, only its ratio is used.
*/
static t_vec	diffuse(t_hit *hit, t_light *l, t_vec base)
{
	t_vec	to_light;
	double	k;

	to_light = vec_norm(vec_sub(l->pos, hit->point));
	k = vec_dot(hit->normal, to_light);
	if (k <= 0)
		return (vec(0, 0, 0));
	return (vec_scale(base, k * l->ratio));
}

/* color = ambient + diffuse of every light that is not blocked */
t_vec	shade(t_scene *s, t_hit *hit, t_ray r)
{
	t_vec	base;
	t_vec	col;
	t_vec	p;
	t_light	*l;

	hit->normal = surface_normal(hit, r);
	base = surface_color(hit);
	col = vec_mul(base, vec_scale(s->amb.color, s->amb.ratio));
	p = vec_add(hit->point, vec_scale(hit->normal, EPSILON));
	l = s->lights;
	while (l)
	{
		if (!in_shadow(s, p, l))
			col = vec_add(col, diffuse(hit, l, base));
		l = l->next;
	}
	return (clamp_color(col));
}
