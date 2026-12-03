/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bump_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 14:17:03 by kexu              #+#    #+#             */
/*   Updated: 2026/10/21 14:17:04 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/* brightness of the texel at (u, v), 0 (black) ~ 1 (white) */
static double	tex_height(t_tex *tx, double u, double v)
{
	unsigned int	c;

	c = tex_pixel(tx, u, v);
	return ((((c >> 16) & 0xFF) + ((c >> 8) & 0xFF) + (c & 0xFF)) / 765.0);
}

/*
** Texture coordinates in 0 ~ 1 (repeated outside):
** sphere: as is, round objects: u as is, v and plane: divided by scale.
*/
static t_vec	tex_uv(t_obj *o, t_vec p)
{
	t_vec	uv;
	double	size;

	uv = obj_uv(o, p);
	size = o->scale;
	if (size <= 0)
		size = 1;
	if (o->type == PLANE)
		uv.x /= size;
	if (o->type != SPHERE)
		uv.y /= size;
	return (uv);
}

/* t: direction where u grows, b: direction where v grows, on the surface */
static void	tangents(t_obj *o, t_vec n, t_vec *t, t_vec *b)
{
	if (o->type == SPHERE)
	{
		*t = vec_norm(vec_cross(n, vec(0, 1, 0)));
		*b = vec_cross(n, *t);
	}
	else if (o->type == PLANE)
		axis_basis(o->axis, t, b);
	else
	{
		*t = vec_norm(vec_cross(o->axis, n));
		*b = o->axis;
	}
}

/*
** Read the texture as a height map: where it gets brighter, the surface
** rises. Tilt the normal against that slope, the light then shows ridges
** although the geometry is still perfectly smooth.
*/
t_vec	bump_normal(t_hit *hit, t_vec n)
{
	t_tex	*tx;
	t_vec	uv;
	t_vec	t;
	t_vec	b;
	double	h;

	tx = hit->obj->bump;
	if (!tx)
		return (n);
	uv = tex_uv(hit->obj, hit->point);
	tangents(hit->obj, n, &t, &b);
	h = tex_height(tx, uv.x, uv.y);
	t = vec_scale(t, tex_height(tx, uv.x + 1.0 / tx->width, uv.y) - h);
	b = vec_scale(b, tex_height(tx, uv.x, uv.y + 1.0 / tx->height) - h);
	return (vec_norm(vec_sub(n, vec_scale(vec_add(t, b), BUMP_STRENGTH))));
}
