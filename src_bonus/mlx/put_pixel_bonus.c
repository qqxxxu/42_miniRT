/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_pixel_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 22:35:36 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 14:19:45 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

void	put_pixel(t_img *img, int x, int y, t_vec color)
{
	char			*dst;
	unsigned int	rgb;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	rgb = ((int)(color.x * 255) << 16) | ((int)(color.y
				* 255) << 8) | (int)(color.z * 255);
	dst = img->addr + y * img->line_len + x * (img->bpp / 8);
	*(unsigned int *)dst = rgb;
}
