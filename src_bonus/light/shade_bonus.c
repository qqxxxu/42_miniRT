/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shade_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 10:08:24 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:47:56 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static t_vec	clamp_color(t_vec c)
{
	return (vec(fmin(c.x, 1), fmin(c.y, 1), fmin(c.z, 1)));
}

/*
** Lambert: brightness = cos(angle between normal and light direction).
** bonus: the light's color tints the object (orange light on white = orange).
*/
static t_vec	diffuse(t_hit *hit, t_light *l, t_vec base)
{
	t_vec	to_light;
	double	k;

	to_light = vec_norm(vec_sub(l->pos, hit->point));
	k = vec_dot(hit->normal, to_light);
	if (k <= 0)
		return (vec(0, 0, 0));
	return (vec_scale(vec_mul(base, l->color), k * l->ratio));
}

/*
** Phong: reflect the light direction on the normal, the closer the
** reflection is to the eye direction, the brighter the highlight.
** ks = strength (0 = no highlight), shine = size (bigger = smaller spot).
** The highlight takes the light's color, not the object's.
*/
static t_vec	specular(t_hit *hit, t_light *l, t_ray r)
{
	t_vec	to_light;
	t_vec	refl;
	double	k;

	if (hit->obj->ks <= 0 || hit->obj->shine <= 0)
		return (vec(0, 0, 0));
	to_light = vec_norm(vec_sub(l->pos, hit->point));
	k = vec_dot(hit->normal, to_light);
	if (k <= 0)
		return (vec(0, 0, 0));
	refl = vec_sub(vec_scale(hit->normal, 2 * k), to_light);
	k = vec_dot(refl, vec_scale(r.dir, -1));
	if (k <= 0)
		return (vec(0, 0, 0));
	k = hit->obj->ks * l->ratio * pow(k, hit->obj->shine);
	return (vec_scale(l->color, k));
}

/* color = ambient + (diffuse + specular) of every light that is not blocked */
t_vec	shade(t_scene *s, t_hit *hit, t_ray r)
{
	t_vec	base;
	t_vec	col;
	t_vec	p;
	t_light	*l;

	if (hit->obj->glow && tex_color(hit, &col))
		return (col);
	hit->normal = surface_normal(hit, r);
	base = surface_color(hit);
	col = vec_mul(base, vec_scale(s->amb.color, s->amb.ratio));
	p = vec_add(hit->point, vec_scale(hit->normal, EPSILON));
	l = s->lights;
	while (l)
	{
		if (!in_shadow(s, p, l))
		{
			col = vec_add(col, diffuse(hit, l, base));
			col = vec_add(col, specular(hit, l, r));
		}
		l = l->next;
	}
	return (clamp_color(col));
}
