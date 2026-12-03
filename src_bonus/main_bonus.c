/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 18:30:00 by kexu              #+#    #+#             */
/*   Updated: 2026/10/21 16:05:08 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	main(int argc, char **argv)
{
	t_rt	rt;

	if (argc != 2)
		return (parse_error("usage: ./miniRT <scene.rt>"));
	ft_bzero(&rt, sizeof(t_rt));
	rt.mlx = mlx_init();
	if (!rt.mlx)
		return (parse_error("mlx_init failed"));
	rt.scene.mlx = rt.mlx;
	if (parse_scene(argv[1], &rt.scene))
	{
		destroy_rt(&rt);
		return (1);
	}
	if (init_mlx(&rt))
		error_exit(&rt, "mlx initialization failed");
	render(&rt);
	mlx_key_hook(rt.win, key_hook, &rt);
	mlx_hook(rt.win, EVENT_CLOSE, MASK_CLOSE, close_hook, &rt);
	mlx_expose_hook(rt.win, expose_hook, &rt);
	mlx_loop(rt.mlx);
	return (0);
}
