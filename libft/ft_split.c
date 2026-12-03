/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 11:01:24 by kexu              #+#    #+#             */
/*   Updated: 2025/11/18 14:46:28 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
Allocates memory and returns an array of strings obtained by spliting 's' using
the character 'c' as a delimiter. The array must end with a null pointer.

Return value:
The array of new string resulting from the split. NULL if the allocation fails.
*/

static int	ft_count(char const *s, char c)
{
	int	count;
	int	flag;

	count = 0;
	flag = 0;
	while (*s)
	{
		if (*s != c && flag == 0)
		{
			flag = 1;
			count++;
		}
		else if (*s == c)
			flag = 0;
		s++;
	}
	return (count);
}

static void	ft_freeall(char **arr, int i)
{
	while (i > 0)
		free(arr[--i]);
	free(arr);
}

static char const	*ft_skipsep(char const *s, char c)
{
	while (*s && *s == c)
		s++;
	return (s);
}

static char const	*ft_skipword(char const *s, char c)
{
	while (*s && *s != c)
		s++;
	return (s);
}

char	**ft_split(char const *s, char c)
{
	char		**arr;
	int			words;
	int			i;
	char const	*start;

	words = ft_count(s, c);
	arr = malloc(sizeof(char *) * (words + 1));
	if (!arr)
		return (NULL);
	i = 0;
	while (*s)
	{
		s = ft_skipsep(s, c);
		if (*s)
		{
			start = s;
			s = ft_skipword(s, c);
			arr[i] = ft_substr(start, 0, s - start);
			if (!arr[i])
				return (ft_freeall(arr, i), NULL);
			i++;
		}
	}
	arr[i] = NULL;
	return (arr);
}
