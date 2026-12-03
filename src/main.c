/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 18:30:00 by kexu              #+#    #+#             */
/*   Updated: 2026/10/19 22:51:54 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	main(int argc, char **argv)
{
	t_rt	rt;

	if (argc != 2)
		return (parse_error("usage: ./miniRT <scene.rt>"));
	ft_bzero(&rt, sizeof(t_rt));
	if (parse_scene(argv[1], &rt.scene))
	{
		free_scene(&rt.scene);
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
