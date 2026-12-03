/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 14:17:40 by kexu              #+#    #+#             */
/*   Updated: 2026/10/21 14:17:41 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

/*"x.rt"->min length*/
int	check_ext(char *file)
{
	int	len;

	len = ft_strlen(file);
	if (len < 4)
		return (1);
	if (ft_strncmp(file + len - 3, ".rt", 3) != 0)
		return (1);
	return (0);
}

/*
** Returns a readable fd, or -1 after printing the error.
** read(fd, NULL, 0) fails on a directory (e.g. "scenes.rt/"), which
** open() alone accepts.
*/
int	open_scene(char *file)
{
	int	fd;

	if (check_ext(file))
		return (parse_error("file must end with .rt"), -1);
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (parse_error("cannot open file"), -1);
	if (read(fd, NULL, 0) < 0)
	{
		close(fd);
		return (parse_error("cannot read file (is it a directory?)"), -1);
	}
	return (fd);
}
