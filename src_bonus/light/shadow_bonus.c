/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 10:08:28 by kexu              #+#    #+#             */
/*   Updated: 2026/10/05 13:48:02 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*
** Shoot a ray from p toward the light: p is in shadow if something is hit
** before reaching the light. p must already be pushed off the surface.
*/
int	in_shadow(t_scene *s, t_vec p, t_light *l)
{
	t_ray	r;
	t_hit	h;
	double	dist;

	r.orig = p;
	r.dir = vec_sub(l->pos, p);
	dist = vec_len(r.dir);
	r.dir = vec_norm(r.dir);
	if (hit_scene(s, r, &h) && h.t < dist)
		return (1);
	return (0);
}
