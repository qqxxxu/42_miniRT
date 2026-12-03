/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   uv_bonus.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 14:17:20 by kexu              #+#    #+#             */
/*   Updated: 2026/10/21 14:17:22 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/* two unit vectors e1, e2 perpendicular to n and to each other */
void	axis_basis(t_vec n, t_vec *e1, t_vec *e2)
{
	t_vec	helper;

	helper = vec(0, 1, 0);
	if (fabs(n.y) > 0.9)
		helper = vec(1, 0, 0);
	*e1 = vec_norm(vec_cross(helper, n));
	*e2 = vec_cross(n, *e1);
}

/* u: 0 ~ 1 around (longitude), v: 0 ~ 1 from top to bottom (latitude) */
static t_vec	sphere_uv(t_obj *o, t_vec p)
{
	t_vec	d;

	d = vec_norm(vec_sub(p, o->pos));
	return (vec(atan2(d.z, d.x) / (2 * M_PI) + 0.5,
			acos(fmax(-1, fmin(1, d.y))) / M_PI, 0));
}

/* u: 0 ~ 1 around the axis, v: distance along the axis from o->pos */
static t_vec	around_axis_uv(t_obj *o, t_vec p)
{
	t_vec	d;
	t_vec	e1;
	t_vec	e2;
	double	m;

	d = vec_sub(p, o->pos);
	m = vec_dot(d, o->axis);
	d = vec_sub(d, vec_scale(o->axis, m));
	axis_basis(o->axis, &e1, &e2);
	return (vec(atan2(vec_dot(d, e2), vec_dot(d, e1)) / (2 * M_PI) + 0.5,
			m, 0));
}

/*
** Surface coordinates of point p, returned in x (u) and y (v).
** plane: both in world units, sphere: both 0 ~ 1,
** cylinder / cone: u 0 ~ 1 around, v in world units along the axis.
*/
t_vec	obj_uv(t_obj *o, t_vec p)
{
	t_vec	e1;
	t_vec	e2;
	t_vec	d;

	if (o->type == SPHERE)
		return (sphere_uv(o, p));
	if (o->type == CYLINDER || o->type == CONE)
		return (around_axis_uv(o, p));
	axis_basis(o->axis, &e1, &e2);
	d = vec_sub(p, o->pos);
	return (vec(vec_dot(d, e1), vec_dot(d, e2), 0));
}
