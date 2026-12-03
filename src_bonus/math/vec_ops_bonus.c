/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 20:07:31 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:48:14 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

double	vec_dot(t_vec a, t_vec b)
{
	double	d;

	d = a.x * b.x + a.y * b.y + a.z * b.z;
	return (d);
}

double	vec_len(t_vec a)
{
	double	len;

	len = sqrt(vec_dot(a, a));
	return (len);
}

t_vec	vec_norm(t_vec a)
{
	double	len;

	len = vec_len(a);
	if (len < EPSILON)
		return (a);
	return (vec_scale(a, 1 / len));
}

t_vec	vec_cross(t_vec a, t_vec b)
{
	return (vec(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y
			* b.x));
}

t_vec	ray_at(t_ray r, double t)
{
	return (vec_add(r.orig, vec_scale(r.dir, t)));
}
