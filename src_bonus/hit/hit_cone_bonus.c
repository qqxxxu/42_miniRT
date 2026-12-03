/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_cone_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 14:16:32 by kexu              #+#    #+#             */
/*   Updated: 2026/10/21 14:16:33 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*
** o->pos = apex (tip), o->axis = normalized, from the apex toward the base,
** o->radius = tan(half angle), o->height = apex to base distance.
** m = distance of a point along the axis from the apex: 0 (tip) ~ height.
** m < 0 would be the mirror cone above the tip, it is rejected.
*/
static int	in_cone_height(t_obj *o, t_ray r, double t)
{
	double	m;

	if (t <= EPSILON)
		return (0);
	m = vec_dot(vec_sub(ray_at(r, t), o->pos), o->axis);
	return (m >= 0 && m <= o->height);
}

/*
** Cone: |X|^2 = (1 + tan^2) * dot(X, A)^2  with X = P - apex
** => q[0] * t^2 + q[1] * t + q[2] = 0
*/
static void	cone_coeffs(t_obj *o, t_ray r, double q[3])
{
	t_vec	x;
	double	k;
	double	dv;
	double	xv;

	x = vec_sub(r.orig, o->pos);
	k = 1 + o->radius * o->radius;
	dv = vec_dot(r.dir, o->axis);
	xv = vec_dot(x, o->axis);
	q[0] = 1 - k * dv * dv;
	q[1] = 2 * (vec_dot(r.dir, x) - k * dv * xv);
	q[2] = vec_dot(x, x) - k * xv * xv;
}

/*
** q[0] can be negative here, so the two roots are sorted first.
** q[0] == 0: the ray is parallel to a side line, the equation is linear.
*/
static int	cone_body(t_obj *o, t_ray r, double *t)
{
	double	q[3];
	double	disc;
	double	t1;
	double	t2;

	cone_coeffs(o, r, q);
	if (fabs(q[0]) < EPSILON)
	{
		if (fabs(q[1]) < EPSILON)
			return (0);
		*t = -q[2] / q[1];
		return (in_cone_height(o, r, *t));
	}
	disc = q[1] * q[1] - 4 * q[0] * q[2];
	if (disc < 0)
		return (0);
	disc = sqrt(disc);
	t1 = fmin((-q[1] - disc) / (2 * q[0]), (-q[1] + disc) / (2 * q[0]));
	t2 = fmax((-q[1] - disc) / (2 * q[0]), (-q[1] + disc) / (2 * q[0]));
	*t = t1;
	if (in_cone_height(o, r, t1))
		return (1);
	*t = t2;
	return (in_cone_height(o, r, t2));
}

/* base: disk of radius tan * height, at height along the axis */
static int	cone_base(t_obj *o, t_ray r, double *t)
{
	t_vec	center;
	t_vec	p;
	double	denom;
	double	base_r;

	center = vec_add(o->pos, vec_scale(o->axis, o->height));
	denom = vec_dot(r.dir, o->axis);
	if (fabs(denom) < EPSILON)
		return (0);
	*t = vec_dot(vec_sub(center, r.orig), o->axis) / denom;
	if (*t <= EPSILON)
		return (0);
	p = vec_sub(ray_at(r, *t), center);
	base_r = o->radius * o->height;
	return (vec_dot(p, p) <= base_r * base_r);
}

/* nearest hit among the side and the base */
int	hit_cone(t_obj *o, t_ray r, double *t)
{
	double	tmp;

	*t = T_MAX;
	if (cone_body(o, r, &tmp) && tmp < *t)
		*t = tmp;
	if (cone_base(o, r, &tmp) && tmp < *t)
		*t = tmp;
	return (*t < T_MAX);
}
