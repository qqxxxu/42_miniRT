/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 11:51:52 by kexu              #+#    #+#             */
/*   Updated: 2025/11/18 14:43:50 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
The	bzero(void)  function  erases the data in the n bytes of the memory starting
at the location pointed to by s, by writing zeros (bytes containing '\0') to
that area.

Return value:
None
*/

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, 0, n);
}
