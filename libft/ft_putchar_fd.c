/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 13:48:07 by kejun             #+#    #+#             */
/*   Updated: 2025/11/19 11:29:20 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
Outputs the character 'c' to the specified file descriptor.

Return value:
None.
*/

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}
