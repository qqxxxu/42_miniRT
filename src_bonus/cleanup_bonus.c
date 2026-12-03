/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qixu <qixu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 12:58:51 by qixu              #+#    #+#             */
/*   Updated: 2026/10/21 18:31:40 by qixu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

static void	free_tex(void *mlx, t_tex *t)
{
	if (!t)
		return ;
	if (t->img)
		mlx_destroy_image(mlx, t->img);
	free(t);
}

void	free_scene(t_scene *s)
{
	t_obj	*next_obj;
	t_light	*next_light;

	while (s->objs)
	{
		next_obj = s->objs->next;
		free_tex(s->mlx, s->objs->bump);
		free_tex(s->mlx, s->objs->tex);
		free(s->objs);
		s->objs = next_obj;
	}
	while (s->lights)
	{
		next_light = s->lights->next;
		free(s->lights);
		s->lights = next_light;
	}
}

void	destroy_rt(t_rt *rt)
{
	free_scene(&rt->scene);
	if (rt->img.ptr)
	{
		mlx_destroy_image(rt->mlx, rt->img.ptr);
		rt->img.ptr = NULL;
	}
	if (rt->win)
	{
		mlx_destroy_window(rt->mlx, rt->win);
		rt->win = NULL;
	}
	mlx_release(rt);
}

void	error_exit(t_rt *rt, char *msg)
{
	ft_putendl_fd("Error", 2);
	if (msg)
		ft_putendl_fd(msg, 2);
	if (rt)
		destroy_rt(rt);
	exit(1);
}
