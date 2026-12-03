/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_objects_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 22:58:14 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 16:07:06 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static t_obj	*new_obj(t_scene *s, t_type type)
{
	t_obj	*o;

	o = ft_calloc(1, sizeof(t_obj));
	if (!o)
		return (NULL);
	o->type = type;
	o->next = s->objs;
	s->objs = o;
	return (o);
}

int	parse_sphere(char **tok, t_scene *s)
{
	t_obj	*o;

	if (count_tokens(tok) < 4)
		return (parse_error("sphere: expected 4 fields"));
	o = new_obj(s, SPHERE);
	if (!o)
		return (parse_error("malloc failed"));
	if (parse_vec(tok[1], &o->pos))
		return (parse_error("sphere: invalid center"));
	if (parse_double(tok[2], &o->radius) || o->radius <= 0)
		return (parse_error("sphere: invalid diameter"));
	if (parse_color(tok[3], &o->color))
		return (parse_error("sphere: invalid color"));
	o->radius /= 2;
	return (parse_extras(tok + 4, o, s->mlx));
}

int	parse_plane(char **tok, t_scene *s)
{
	t_obj	*o;

	if (count_tokens(tok) < 4)
		return (parse_error("plane: expected 4 fields"));
	o = new_obj(s, PLANE);
	if (!o)
		return (parse_error("malloc failed"));
	if (parse_vec(tok[1], &o->pos))
		return (parse_error("plane: invalid point"));
	if (parse_vec(tok[2], &o->axis) || check_normalized(o->axis))
		return (parse_error("plane: invalid normal"));
	if (parse_color(tok[3], &o->color))
		return (parse_error("plane: invalid color"));
	o->axis = vec_norm(o->axis);
	return (parse_extras(tok + 4, o, s->mlx));
}

int	parse_cylinder(char **tok, t_scene *s)
{
	t_obj	*o;

	if (count_tokens(tok) < 6)
		return (parse_error("cylinder: expected 6 fields"));
	o = new_obj(s, CYLINDER);
	if (!o)
		return (parse_error("malloc failed"));
	if (parse_vec(tok[1], &o->pos))
		return (parse_error("cylinder: invalid center"));
	if (parse_vec(tok[2], &o->axis) || check_normalized(o->axis))
		return (parse_error("cylinder: invalid axis"));
	if (parse_double(tok[3], &o->radius) || o->radius <= 0)
		return (parse_error("cylinder: invalid diameter"));
	if (parse_double(tok[4], &o->height) || o->height <= 0)
		return (parse_error("cylinder: invalid height"));
	if (parse_color(tok[5], &o->color))
		return (parse_error("cylinder: invalid color"));
	o->radius /= 2;
	o->axis = vec_norm(o->axis);
	return (parse_extras(tok + 6, o, s->mlx));
}

int	parse_cone(char **tok, t_scene *s)
{
	t_obj	*o;

	if (count_tokens(tok) < 6)
		return (parse_error("cone: expected 6 fields"));
	o = new_obj(s, CONE);
	if (!o)
		return (parse_error("malloc failed"));
	if (parse_vec(tok[1], &o->pos))
		return (parse_error("cone: invalid apex"));
	if (parse_vec(tok[2], &o->axis) || check_normalized(o->axis))
		return (parse_error("cone: invalid axis"));
	if (parse_double(tok[3], &o->radius) || o->radius <= 0)
		return (parse_error("cone: invalid diameter"));
	if (parse_double(tok[4], &o->height) || o->height <= 0)
		return (parse_error("cone: invalid height"));
	if (parse_color(tok[5], &o->color))
		return (parse_error("cone: invalid color"));
	o->radius = (o->radius / 2) / o->height;
	o->axis = vec_norm(o->axis);
	return (parse_extras(tok + 6, o, s->mlx));
}
