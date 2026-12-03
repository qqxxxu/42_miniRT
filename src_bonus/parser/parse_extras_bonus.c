/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_extras_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:10:47 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 16:15:42 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static int	read_spec(char *val, t_obj *o)
{
	char	*comma;

	if (o->shine > 0)
		return (parse_error("spec: declared twice"));
	comma = ft_strchr(val, ',');
	if (!comma)
		return (parse_error("spec: expected ks,shine"));
	*comma = '\0';
	if (parse_double(val, &o->ks) || check_range(o->ks, 0, 1))
		return (parse_error("spec: ks must be in [0,1]"));
	if (parse_double(comma + 1, &o->shine) || o->shine <= 0)
		return (parse_error("spec: shine must be > 0"));
	return (0);
}

static int	read_checker(char *val, t_obj *o)
{
	char	*comma;

	if (o->checker > 0)
		return (parse_error("checker: declared twice"));
	comma = ft_strrchr(val, ',');
	if (!comma)
		return (parse_error("checker: expected R,G,B,scale"));
	*comma = '\0';
	if (parse_color(val, &o->color2))
		return (parse_error("checker: invalid color"));
	if (parse_double(comma + 1, &o->scale) || o->scale <= 0)
		return (parse_error("checker: scale must be > 0"));
	o->checker = 1;
	return (0);
}

static int	parse_one(char *arg, t_obj *o, void *mlx)
{
	if (ft_strncmp(arg, "spec:", 5) == 0)
		return (read_spec(arg + 5, o));
	if (ft_strncmp(arg, "checker:", 8) == 0)
		return (read_checker(arg + 8, o));
	if (ft_strncmp(arg, "bump:", 5) == 0)
		return (load_texture(mlx, arg + 5, &o->bump));
	if (ft_strncmp(arg, "tex:", 4) == 0)
		return (load_texture(mlx, arg + 4, &o->tex));
	if (ft_strncmp(arg, "glow", 5) == 0)
	{
		if (o->glow)
			return (parse_error("glow: declared twice"));
		o->glow = 1;
		return (0);
	}
	return (parse_error("invalid extra parameter"));
}

int	parse_extras(char **tok, t_obj *o, void *mlx)
{
	int	i;

	i = 0;
	while (tok[i])
	{
		if (parse_one(tok[i], o, mlx))
			return (1);
		i++;
	}
	if (o->glow && !o->tex)
		return (parse_error("glow: needs tex"));
	return (0);
}
