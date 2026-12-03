/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 13:35:53 by kexu              #+#    #+#             */
/*   Updated: 2025/11/18 14:57:04 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
Allocates memory and returns a string representing the integer received as an
argument. Negative numbers must be handled.

Return value:
The string representing the integer. NULL is the allocation fails.
*/

static size_t	ft_nlen(int n)
{
	size_t	len;

	len = 0;
	if (n <= 0)
		len = 1;
	while (n)
	{
		n /= 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	char	*s;
	long	nb;
	size_t	len;

	nb = n;
	len = ft_nlen(n);
	s = malloc(len + 1);
	if (!s)
		return (NULL);
	s[len] = '\0';
	if (nb < 0)
		nb = -nb;
	while (len--)
	{
		s[len] = nb % 10 + '0';
		nb /= 10;
		if (len == 0 && n < 0)
			s[0] = '-';
	}
	return (s);
}
