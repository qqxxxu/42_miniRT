/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:09:54 by qixu              #+#    #+#             */
/*   Updated: 2026/10/18 23:10:34 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_ambient(char **tok, t_scene *s)
{
	if (s->has_a == 1)
		return (parse_error("ambient: declared more than once"));
	if (count_tokens(tok) != 3)
		return (parse_error("ambient: expected 3 fields"));
	if (parse_double(tok[1], &s->amb.ratio) || check_range(s->amb.ratio, 0, 1))
		return (parse_error("ambient: ratio must be in [0,1]"));
	if (parse_color(tok[2], &s->amb.color))
		return (parse_error("ambient: invalid color"));
	s->has_a = 1;
	return (0);
}

int	parse_camera(char **tok, t_scene *s)
{
	if (s->has_c)
		return (parse_error("camera: declared more than once"));
	if (count_tokens(tok) != 4)
		return (parse_error("camera: expected 4 fields"));
	if (parse_vec(tok[1], &s->cam.pos))
		return (parse_error("camera: invalid position"));
	if (parse_vec(tok[2], &s->cam.dir) || check_normalized(s->cam.dir))
		return (parse_error("camera: invalid direction"));
	if (parse_double(tok[3], &s->cam.fov) || s->cam.fov <= 0
		|| s->cam.fov >= 180)
		return (parse_error("camera: fov must be in (0,180)"));
	s->cam.dir = vec_norm(s->cam.dir);
	s->has_c = 1;
	return (0);
}

int	parse_light(char **tok, t_scene *s)
{
	t_light	*l;

	if (s->has_l)
		return (parse_error("light: declared more than once"));
	if (count_tokens(tok) != 4)
		return (parse_error("light: expected 4 fields"));
	l = ft_calloc(1, sizeof(t_light));
	if (!l)
		return (parse_error("malloc failed"));
	l->next = s->lights;
	s->lights = l;
	if (parse_vec(tok[1], &l->pos))
		return (parse_error("light: invalid position"));
	if (parse_double(tok[2], &l->ratio) || check_range(l->ratio, 0, 1))
		return (parse_error("light: ratio must be in [0,1]"));
	if (parse_color(tok[3], &l->color))
		return (parse_error("light: invalid color"));
	s->has_l = 1;
	return (0);
}
