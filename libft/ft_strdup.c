/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 16:32:01 by kejun             #+#    #+#             */
/*   Updated: 2025/11/18 14:46:44 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
The	strdup(void) function allocates sufficient memory for a copy of the string
s1, does the copy, and returns a pointer to it.

Returen value:
A pointer to the new string. NULL is the memory allocation fails.
*/

char	*ft_strdup(const char *s)
{
	size_t	len;
	char	*dup;
	char	*start;

	len = ft_strlen(s);
	dup = malloc(len + 1);
	if (!dup)
		return (NULL);
	start = dup;
	while (*s)
		*dup++ = *s++;
	*dup = '\0';
	return (start);
}
