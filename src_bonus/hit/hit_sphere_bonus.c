/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_sphere_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 16:26:02 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:47:43 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*
** Ray: P = O + tD    Sphere: |P - C|^2 = r^2
** => t^2 + b*t + c = 0   (a = dot(D, D) = 1, D is normalized)
**    oc = O - C,  b = 2 * dot(D, oc),  c = dot(oc, oc) - r^2
** Keeps the nearest t > EPSILON (t2 when the camera is inside the sphere).
*/
int	hit_sphere(t_obj *o, t_ray r, double *t)
{
	t_vec	oc;
	double	b;
	double	c;
	double	disc;

	oc = vec_sub(r.orig, o->pos);
	b = 2 * vec_dot(r.dir, oc);
	c = vec_dot(oc, oc) - o->radius * o->radius;
	disc = b * b - 4 * c;
	if (disc < 0)
		return (0);
	disc = sqrt(disc);
	*t = (-b - disc) / 2;
	if (*t > EPSILON)
		return (1);
	*t = (-b + disc) / 2;
	if (*t > EPSILON)
		return (1);
	return (0);
}
