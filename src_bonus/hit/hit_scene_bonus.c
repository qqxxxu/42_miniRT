/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_scene_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 10:03:05 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:47:37 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	hit_obj(t_obj *o, t_ray r, double *t)
{
	if (o->type == SPHERE)
		return (hit_sphere(o, r, t));
	if (o->type == PLANE)
		return (hit_plane(o, r, t));
	if (o->type == CYLINDER)
		return (hit_cylinder(o, r, t));
	if (o->type == CONE)
		return (hit_cone(o, r, t));
	return (0);
}

/* nearest object along the ray; fills hit->t, hit->obj and hit->point */
int	hit_scene(t_scene *s, t_ray r, t_hit *hit)
{
	t_obj	*o;
	double	t;

	hit->t = T_MAX;
	hit->obj = NULL;
	o = s->objs;
	while (o)
	{
		if (hit_obj(o, r, &t) && t < hit->t)
		{
			hit->t = t;
			hit->obj = o;
		}
		o = o->next;
	}
	if (!hit->obj)
		return (0);
	hit->point = ray_at(r, hit->t);
	return (1);
}

/* on a cap the normal is +-axis, on the side it points away from the axis */
static t_vec	cylinder_normal(t_obj *o, t_vec p)
{
	double	m;

	m = vec_dot(vec_sub(p, o->pos), o->axis);
	if (m >= o->height / 2 - EPSILON)
		return (o->axis);
	if (m <= -o->height / 2 + EPSILON)
		return (vec_scale(o->axis, -1));
	return (vec_norm(vec_sub(vec_sub(p, o->pos), vec_scale(o->axis, m))));
}

/*
** base: +axis (it faces away from the apex)
** side: gradient of |X|^2 - (1 + tan^2) * dot(X, A)^2, X = p - apex
*/
static t_vec	cone_normal(t_obj *o, t_vec p)
{
	t_vec	x;
	double	m;

	x = vec_sub(p, o->pos);
	m = vec_dot(x, o->axis);
	if (m >= o->height - EPSILON)
		return (o->axis);
	m *= 1 + o->radius * o->radius;
	return (vec_norm(vec_sub(x, vec_scale(o->axis, m))));
}

/* outward normal at point p, not yet flipped toward the camera */
t_vec	obj_normal(t_obj *o, t_vec p)
{
	if (o->type == SPHERE)
		return (vec_norm(vec_sub(p, o->pos)));
	if (o->type == CYLINDER)
		return (cylinder_normal(o, p));
	if (o->type == CONE)
		return (cone_normal(o, p));
	return (o->axis);
}
