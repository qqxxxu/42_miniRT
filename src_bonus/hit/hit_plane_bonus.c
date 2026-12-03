/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_plane_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 14:29:41 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:47:34 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*
** Ray: P = O + tD    Plane: dot(P - P0, N) = 0
** => t = dot(P0 - O, N) / dot(D, N)
** dot(D, N) close to 0: the ray is parallel to the plane, no hit.
*/
int	hit_plane(t_obj *o, t_ray r, double *t)
{
	double	denom;

	denom = vec_dot(r.dir, o->axis);
	if (fabs(denom) < EPSILON)
		return (0);
	*t = vec_dot(vec_sub(o->pos, r.orig), o->axis) / denom;
	if (*t > EPSILON)
		return (1);
	return (0);
}
