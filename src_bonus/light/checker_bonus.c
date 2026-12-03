/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 14:17:12 by kexu              #+#    #+#             */
/*   Updated: 2026/10/21 14:17:13 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*
** Number of squares around a round object: an EVEN whole number,
** so the last square meets the first one without a seam.
*/
static int	squares_around(t_obj *o, double size)
{
	int		n;
	double	r;

	r = o->radius;
	if (o->type == CONE)
		r = o->radius * o->height;
	n = 2 * (int)round(M_PI * r / size);
	if (n < 2)
		n = 2;
	return (n);
}

/*
** Which square is the point in? (column + row) even -> color, odd -> color2.
** o->scale = size of one square in world units.
*/
t_vec	checker_color(t_hit *hit)
{
	t_obj	*o;
	t_vec	uv;
	double	size;
	int		n;
	long	cell;

	o = hit->obj;
	size = o->scale;
	if (size <= 0)
		size = 1;
	uv = obj_uv(o, hit->point);
	if (o->type == PLANE)
		cell = (long)floor(uv.x / size) + (long)floor(uv.y / size);
	else
	{
		n = squares_around(o, size);
		if (o->type == SPHERE)
			cell = (long)floor(uv.x * n) + (long)floor(uv.y * n / 2);
		else
			cell = (long)floor(uv.x * n) + (long)floor(uv.y / size);
	}
	if (cell % 2 == 0)
		return (o->color);
	return (o->color2);
}
