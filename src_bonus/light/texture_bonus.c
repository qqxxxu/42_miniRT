/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 14:18:03 by kexu              #+#    #+#             */
/*   Updated: 2026/10/21 14:18:04 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/* raw 0xRRGGBB of the texel at (u, v); u, v in 0 ~ 1, repeated outside */
int	tex_pixel(t_tex *tx, double u, double v)
{
	int		x;
	int		y;
	char	*px;

	u -= floor(u);
	v -= floor(v);
	x = (int)(u * tx->width) % tx->width;
	y = (int)(v * tx->height) % tx->height;
	px = tx->addr + y * tx->line_len + x * (tx->bpp / 8);
	return (*(unsigned int *)px & 0xFFFFFF);
}

/*
** Plane: the image is shown ONCE, its bottom-left corner at o->pos,
** o->scale = its width in world units (height follows the image ratio).
** Image rows go down while v goes up, so v is flipped.
** Returns 0 outside the image.
*/
static int	plane_tex_uv(t_obj *o, t_vec *uv)
{
	double	w;

	w = o->scale;
	if (w <= 0)
		w = 1;
	uv->x = uv->x / w;
	uv->y = 1 - uv->y / (w * o->tex->height / o->tex->width);
	return (uv->x >= 0 && uv->x < 1 && uv->y >= 0 && uv->y < 1);
}

/*
** Color texture pixel at the hit point, 0 if none or see-through (TEX_KEY).
** What happens with it is decided by o->glow (see shade / surface_color).
** Round objects: the image goes once around, top of the image = top.
*/
int	tex_color(t_hit *hit, t_vec *c)
{
	t_obj			*o;
	t_vec			uv;
	unsigned int	px;

	o = hit->obj;
	if (!o->tex)
		return (0);
	uv = obj_uv(o, hit->point);
	if (o->type == PLANE && !plane_tex_uv(o, &uv))
		return (0);
	if (o->type == CYLINDER)
		uv.y = 0.5 - uv.y / o->height;
	if (o->type == CONE)
		uv.y = uv.y / o->height;
	px = tex_pixel(o->tex, uv.x, uv.y);
	if (px == TEX_KEY)
		return (0);
	*c = vec(((px >> 16) & 0xFF) / 255.0, ((px >> 8) & 0xFF) / 255.0,
			(px & 0xFF) / 255.0);
	return (1);
}
