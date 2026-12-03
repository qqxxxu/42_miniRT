/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:16:45 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 18:26:32 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	load_texture(void *mlx, char *path, t_tex **tex)
{
	t_tex	*t;

	if (*tex)
		return (parse_error("texture: declared twice"));
	t = ft_calloc(1, sizeof(t_tex));
	if (!t)
		return (parse_error("malloc failed"));
	*tex = t;
	t->img = mlx_xpm_file_to_image(mlx, path, &t->width, &t->height);
	if (!t->img)
		return (parse_error("cannot load texture"));
	t->addr = mlx_get_data_addr(t->img, &t->bpp, &t->line_len, &t->endian);
	return (0);
}
