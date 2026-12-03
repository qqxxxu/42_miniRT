/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 14:30:00 by kexu              #+#    #+#             */
/*   Updated: 2026/10/23 00:12:41 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_BONUS_H
# define MINIRT_BONUS_H

# include "get_next_line_bonus.h"
# include "libft.h"
# include "mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/* ========================================================================== */
/*  CONSTANTS                                                                 */
/* ========================================================================== */

# define WIDTH 1000
# define HEIGHT 700
# define EPSILON 1e-4
# define T_MAX 1e30
# define VALUE_MAX 1e6
# define BUMP_STRENGTH 2.0
# define TEX_KEY 0xFF00FF
# ifdef __APPLE__
#  define KEY_ESC 53
# else
#  define KEY_ESC 65307
# endif
# define EVENT_CLOSE 17
# define MASK_CLOSE 131072

/* ========================================================================== */
/*  BASIC TYPES  (Kejun: math)                                                */
/* ========================================================================== */

/* x,y,z for points and directions; also r,g,b in 0.0 ~ 1.0 for colors */
typedef struct s_vec
{
	double			x;
	double			y;
	double			z;
}					t_vec;

typedef struct s_ray
{
	t_vec			orig;
	t_vec			dir;
}					t_ray;

/* ========================================================================== */
/*  SCENE  (qixu fills it in the parser, Kejun reads it in the renderer)      */
/* ========================================================================== */

typedef enum e_type
{
	SPHERE,
	PLANE,
	CYLINDER,
	CONE
}					t_type;

/* BONUS reserved: bump map loaded from an .xpm file */
typedef struct s_tex
{
	void			*img;
	char			*addr;
	int				width;
	int				height;
	int				bpp;
	int				line_len;
	int				endian;
}					t_tex;

/*
** pos     sp: center | pl: point on plane | cy: center | co: apex
** axis    pl: normal | cy/co: axis (normalized)
** radius  sp/cy: diameter / 2 | co: tan(half angle)
** height  cy/co only
** ---- BONUS reserved: all 0 / NULL in mandatory thanks to ft_calloc ----
** ks, shine        specular (Phong)
** checker          1 = checkerboard, color2 = second color, scale = size
** bump             bump texture, NULL = no bump
** tex              color texture, TEX_KEY pixels = see-through
** glow             1: tex pixels glow (no light/shadow), 0: tex is shaded
*/
typedef struct s_obj
{
	t_type			type;
	t_vec			pos;
	t_vec			axis;
	double			radius;
	double			height;
	t_vec			color;
	double			ks;
	double			shine;
	int				checker;
	t_vec			color2;
	double			scale;
	t_tex			*bump;
	t_tex			*tex;
	int				glow;
	struct s_obj	*next;
}					t_obj;

/* mandatory: parser refuses a 2nd light | bonus: list of colored lights */
typedef struct s_light
{
	t_vec			pos;
	double			ratio;
	t_vec			color;
	struct s_light	*next;
}					t_light;

typedef struct s_amb
{
	double			ratio;
	t_vec			color;
}					t_amb;

/*
** pos, dir, fov    filled by the parser
** right, up        filled by camera_setup() (Kejun)
** half_w, half_h   half size of the viewport at distance 1
*/
typedef struct s_camera
{
	t_vec			pos;
	t_vec			dir;
	double			fov;
	t_vec			right;
	t_vec			up;
	double			half_w;
	double			half_h;
}					t_camera;

/* has_a / has_c / has_l: used by the parser to detect duplicates */
typedef struct s_scene
{
	t_amb			amb;
	t_camera		cam;
	t_light			*lights;
	t_obj			*objs;
	int				has_a;
	int				has_c;
	int				has_l;
	void			*mlx;
}					t_scene;

/* ========================================================================== */
/*  HIT RECORD  (Kejun)                                                       */
/* ========================================================================== */

typedef struct s_hit
{
	double			t;
	t_vec			point;
	t_vec			normal;
	t_obj			*obj;
}					t_hit;

/* ========================================================================== */
/*  MLX  (qixu)                                                               */
/* ========================================================================== */

typedef struct s_img
{
	void			*ptr;
	char			*addr;
	int				bpp;
	int				line_len;
	int				endian;
}					t_img;

typedef struct s_rt
{
	void			*mlx;
	void			*win;
	t_img			img;
	t_scene			scene;
}					t_rt;

/* ========================================================================== */
/*  KEJUN - math / render                                                     */
/* ========================================================================== */

/* math/vec_basic.c */
t_vec				vec(double x, double y, double z);
t_vec				vec_add(t_vec a, t_vec b);
t_vec				vec_sub(t_vec a, t_vec b);
t_vec				vec_scale(t_vec a, double s);
t_vec				vec_mul(t_vec a, t_vec b);

/* math/vec_ops.c */
double				vec_dot(t_vec a, t_vec b);
t_vec				vec_cross(t_vec a, t_vec b);
double				vec_len(t_vec a);
t_vec				vec_norm(t_vec a);
t_vec				ray_at(t_ray r, double t);

/* render/camera.c */
void				camera_setup(t_camera *cam);
t_ray				camera_ray(t_camera *cam, int x, int y);

/* hit/ : each hit_xxx returns 1 and sets *t if hit with EPSILON < t */
int					hit_sphere(t_obj *o, t_ray r, double *t);
int					hit_plane(t_obj *o, t_ray r, double *t);
int					hit_cylinder(t_obj *o, t_ray r, double *t);
int					hit_obj(t_obj *o, t_ray r, double *t);
int					hit_scene(t_scene *s, t_ray r, t_hit *hit);
t_vec				obj_normal(t_obj *o, t_vec p);

/* light/ */
t_vec				shade(t_scene *s, t_hit *hit, t_ray r);
int					in_shadow(t_scene *s, t_vec p, t_light *l);
t_vec				surface_color(t_hit *hit);
t_vec				surface_normal(t_hit *hit, t_ray r);

/* render/render.c */
void				render(t_rt *rt);

/* ========================================================================== */
/*  QIXU - parser / mlx / cleanup                                             */
/* ========================================================================== */

/* parser/ */
int					parse_scene(char *file, t_scene *s);
int					parse_ambient(char **tok, t_scene *s);
int					parse_camera(char **tok, t_scene *s);
int					parse_light(char **tok, t_scene *s);
int					parse_sphere(char **tok, t_scene *s);
int					parse_plane(char **tok, t_scene *s);
int					parse_cylinder(char **tok, t_scene *s);
int					parse_vec(char *str, t_vec *v);
int					parse_color(char *str, t_vec *c);
int					parse_double(char *str, double *d);
int					check_range(double v, double min, double max);
int					check_normalized(t_vec v);
int					parse_error(char *msg);
void				free_split(char **arr);
int					count_tokens(char **arr);
char				**split_ws(char *line);
int					check_ext(char *file);
int					open_scene(char *file);

/* mlx/ */
int					init_mlx(t_rt *rt);
void				put_pixel(t_img *img, int x, int y, t_vec color);
int					key_hook(int key, t_rt *rt);
int					close_hook(t_rt *rt);
int					expose_hook(t_rt *rt);

/* mlx/mlx_release_linux_bonus.c or mlx_release_mac_bonus.c (Makefile) */
void				mlx_release(t_rt *rt);

/* cleanup */
void				free_scene(t_scene *s);
void				destroy_rt(t_rt *rt);
void				error_exit(t_rt *rt, char *msg);

/* ========================================================================== */
/*  BONUS                                                                     */
/* ========================================================================== */

/* Kejun */
int					hit_cone(t_obj *o, t_ray r, double *t);
void				axis_basis(t_vec n, t_vec *e1, t_vec *e2);
t_vec				obj_uv(t_obj *o, t_vec p);
t_vec				checker_color(t_hit *hit);
t_vec				bump_normal(t_hit *hit, t_vec n);
int					tex_pixel(t_tex *tx, double u, double v);
int					tex_color(t_hit *hit, t_vec *c);

/* qixu */
int					parse_cone(char **tok, t_scene *s);
int					parse_extras(char **tok, t_obj *o, void *mlx);
int					load_texture(void *mlx, char *path, t_tex **tex);

#endif
