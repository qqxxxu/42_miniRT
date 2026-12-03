/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 16:43:57 by qixu              #+#    #+#             */
/*   Updated: 2026/10/17 16:47:48 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

char	**split_ws(char *line)
{
	int		i;
	char	**arr;

	if (!line)
		return (NULL);
	i = 0;
	while (line[i])
	{
		if (ft_strchr("\t\n\r\v\f", line[i]))
			line[i] = ' ';
		i++;
	}
	arr = ft_split(line, ' ');
	if (!arr)
		return (NULL);
	return (arr);
}
