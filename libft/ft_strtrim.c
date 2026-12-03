/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kejun <kejun@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 10:23:38 by kexu              #+#    #+#             */
/*   Updated: 2025/11/25 00:35:32 by kejun            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
Allocates memory and returns a copy of 's1' with characters from 'set' removed
from the begining and the end.

Return value:
The trimmed string. NULL if allocation fails.
*/

static int	is_set(char c, char const *set)
{
	while (*set)
	{
		if (c == *set++)
			return (1);
	}
	return (0);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char		*trimmed;
	char const	*start;
	char const	*end;
	size_t		len;

	start = s1;
	while (*start && is_set(*start, set))
		start++;
	end = s1 + ft_strlen(s1);
	while (end > start && is_set(*(end - 1), set))
		end--;
	len = end - start;
	trimmed = malloc(len + 1);
	if (!trimmed)
		return (NULL);
	ft_memcpy(trimmed, start, len);
	trimmed[len] = '\0';
	return (trimmed);
}
