/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 14:01:40 by kexu              #+#    #+#             */
/*   Updated: 2025/11/21 10:53:56 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
The function ft_memset fill the first n bytes of the memory area pointed to
by s with the byte c. Both s and c are interpreted as unsigned char.
If n is zero, the function does not access the object pointed to by s.
If s does not point to a valid writable memory block large enough for n bytes,
the behavior is undefined.

Return value:
A pointer to memory area s.
*/

/* To concert the s without changing the original, using
a temporary variable p. */

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned char	*p;

	p = (unsigned char *)s;
	while (n--)
		*p++ = (unsigned char)c;
	return (s);
}
