/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 21:16:49 by qixu              #+#    #+#             */
/*   Updated: 2026/10/20 20:41:55 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static int	check_element(char **tok, t_scene *s)
{
	if (ft_strncmp(tok[0], "A", 2) == 0)
		return (parse_ambient(tok, s));
	if (ft_strncmp(tok[0], "C", 2) == 0)
		return (parse_camera(tok, s));
	if (ft_strncmp(tok[0], "L", 2) == 0)
		return (parse_light(tok, s));
	if (ft_strncmp(tok[0], "sp", 3) == 0)
		return (parse_sphere(tok, s));
	if (ft_strncmp(tok[0], "pl", 3) == 0)
		return (parse_plane(tok, s));
	if (ft_strncmp(tok[0], "cy", 3) == 0)
		return (parse_cylinder(tok, s));
	if (ft_strncmp(tok[0], "co", 3) == 0)
		return (parse_cone(tok, s));
	return (parse_error("unknown identifier"));
}

static int	parse_line(char *line, t_scene *s)
{
	char	**tok;
	int		ret;

	tok = split_ws(line);
	if (!tok)
		return (parse_error("malloc failed"));
	ret = 0;
	if (tok[0])
		ret = check_element(tok, s);
	free_split(tok);
	return (ret);
}

static int	check_required(t_scene *s)
{
	if (!s->has_a && !s->has_c && !s->has_l && !s->objs)
		return (parse_error("empty scene"));
	if (!s->has_a)
		return (parse_error("missing ambient light (A)"));
	if (!s->has_c)
		return (parse_error("missing camera (C)"));
	if (!s->has_l)
		return (parse_error("missing light (L)"));
	return (0);
}

int	parse_scene(char *file, t_scene *s)
{
	int		fd;
	int		ret;
	char	*line;

	fd = open_scene(file);
	if (fd < 0)
		return (1);
	ret = 0;
	line = get_next_line(fd);
	while (line && ret == 0)
	{
		ret = parse_line(line, s);
		free(line);
		line = get_next_line(fd);
	}
	free(line);
	get_next_line(-1);
	close(fd);
	if (ret)
		return (1);
	return (check_required(s));
}
