/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_cylinder_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 15:00:00 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:47:30 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*
** o->pos is the center of the cylinder, o->axis its normalized axis.
** m = position of the point along the axis, measured from the center.
** The side only counts between the two caps: -height/2 <= m <= height/2.
*/
static int	in_height(t_obj *o, t_ray r, double t)
{
	double	m;

	if (t <= EPSILON)
		return (0);
	m = vec_dot(vec_sub(ray_at(r, t), o->pos), o->axis);
	return (fabs(m) <= o->height / 2);
}

/*
** Side: remove the axis part of D and of (O - C), the problem becomes
** a 2D circle of radius r => a*t^2 + b*t + c = 0 (a != 1 here).
** a close to 0: the ray is parallel to the axis, it can't hit the side.
*/
static int	hit_body(t_obj *o, t_ray r, double *t)
{
	t_vec	d;
	t_vec	oc;
	double	a;
	double	b;
	double	disc;

	d = vec_sub(r.dir, vec_scale(o->axis, vec_dot(r.dir, o->axis)));
	oc = vec_sub(r.orig, o->pos);
	oc = vec_sub(oc, vec_scale(o->axis, vec_dot(oc, o->axis)));
	a = vec_dot(d, d);
	if (a < EPSILON)
		return (0);
	b = 2 * vec_dot(d, oc);
	disc = b * b - 4 * a * (vec_dot(oc, oc) - o->radius * o->radius);
	if (disc < 0)
		return (0);
	disc = sqrt(disc);
	*t = (-b - disc) / (2 * a);
	if (in_height(o, r, *t))
		return (1);
	*t = (-b + disc) / (2 * a);
	if (in_height(o, r, *t))
		return (1);
	return (0);
}

/*
** Cap: a plane through `center` with normal o->axis,
** only the disk of radius r around `center` counts.
*/
static int	hit_cap(t_obj *o, t_ray r, t_vec center, double *t)
{
	double	denom;
	t_vec	p;

	denom = vec_dot(r.dir, o->axis);
	if (fabs(denom) < EPSILON)
		return (0);
	*t = vec_dot(vec_sub(center, r.orig), o->axis) / denom;
	if (*t <= EPSILON)
		return (0);
	p = vec_sub(ray_at(r, *t), center);
	return (vec_dot(p, p) <= o->radius * o->radius);
}

/* nearest hit among the side and the two caps */
int	hit_cylinder(t_obj *o, t_ray r, double *t)
{
	double	tmp;
	t_vec	half;

	*t = T_MAX;
	half = vec_scale(o->axis, o->height / 2);
	if (hit_body(o, r, &tmp) && tmp < *t)
		*t = tmp;
	if (hit_cap(o, r, vec_add(o->pos, half), &tmp) && tmp < *t)
		*t = tmp;
	if (hit_cap(o, r, vec_sub(o->pos, half), &tmp) && tmp < *t)
		*t = tmp;
	return (*t < T_MAX);
}
