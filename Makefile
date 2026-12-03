NAME		= miniRT

CC			= cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP -std=gnu17

SRC_DIR		= src
OBJ_DIR		= obj
INC_DIR		= includes

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

UNAME		:= $(shell uname)
ifeq ($(UNAME), Darwin)
	MLX_DIR		= minilibx_opengl
	MLX_FLAGS	= -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit
	MLX_RELEASE	= mlx/mlx_release_mac.c
	MLX_REL_B	= mlx/mlx_release_mac_bonus.c
else
	MLX_DIR		= minilibx-linux
	MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lz
	MLX_RELEASE	= mlx/mlx_release_linux.c
	MLX_REL_B	= mlx/mlx_release_linux_bonus.c
endif
MLX			= $(MLX_DIR)/libmlx.a

INCLUDES	= -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR) -I$(SRC_DIR)/gnl \
			  -I$(SRC_B_DIR)/gnl

# paths relative to src/ ; add new files here (math/, render/, hit/, ...)
SRC			= main.c \
			  cleanup.c \
			  math/vec_basic.c \
			  math/vec_ops.c \
			  render/camera.c \
			  render/render.c \
			  hit/hit_sphere.c \
			  hit/hit_plane.c \
			  hit/hit_cylinder.c \
			  hit/hit_scene.c \
			  light/surface.c \
			  light/shadow.c \
			  light/shade.c \
			  mlx/open_window.c \
			  mlx/put_pixel.c \
			  $(MLX_RELEASE) \
			  mlx/hooks.c \
			  parser/parse_utils.c \
			  parser/parse_check.c \
			  parser/parse_vec.c \
			  parser/parse_split.c \
			  parser/parse_elements.c \
			  parser/parse_objects.c \
			  gnl/get_next_line.c \
			  parser/parse_file.c \
			  parser/parse_scene.c \


OBJ			= $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

NAME_BONUS	= miniRT_bonus
SRC_B_DIR	= src_bonus
OBJ_B_DIR	= $(OBJ_DIR)/bonus

# paths relative to src_bonus/
SRC_BONUS	= main_bonus.c \
			  math/vec_basic_bonus.c \
			  math/vec_ops_bonus.c \
			  render/camera_bonus.c \
			  hit/hit_sphere_bonus.c \
			  hit/hit_plane_bonus.c \
			  hit/hit_cylinder_bonus.c \
			  hit/hit_cone_bonus.c \
			  hit/hit_scene_bonus.c \
			  light/surface_bonus.c \
			  light/shadow_bonus.c \
			  light/shade_bonus.c \
			  light/uv_bonus.c \
			  light/checker_bonus.c \
			  light/bump_bonus.c \
			  light/texture_bonus.c \
			  render/render_bonus.c \
			  cleanup_bonus.c \
			  mlx/open_window_bonus.c \
			  mlx/put_pixel_bonus.c \
			  $(MLX_REL_B) \
			  mlx/hooks_bonus.c \
			  parser/parse_utils_bonus.c \
			  parser/parse_check_bonus.c \
			  parser/parse_vec_bonus.c \
			  parser/parse_split_bonus.c \
			  parser/parse_elements_bonus.c \
			  parser/parse_objects_bonus.c \
			  gnl/get_next_line_bonus.c \
			  parser/parse_file_bonus.c \
			  parser/parse_scene_bonus.c \
			  parser/parse_extras_bonus.c \
			  parser/parse_texture_bonus.c

OBJ_BONUS	= $(addprefix $(OBJ_B_DIR)/, $(SRC_BONUS:.c=.o))
DEP			= $(OBJ:.o=.d) $(OBJ_BONUS:.o=.d)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX_FLAGS) -lm -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(LIBFT) $(MLX) $(OBJ_BONUS)
	$(CC) $(CFLAGS) $(OBJ_BONUS) $(LIBFT) $(MLX_FLAGS) -lm -o $(NAME_BONUS)

$(OBJ_B_DIR)/%.o: $(SRC_B_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
ifeq ($(UNAME),Linux)
	$(MAKE) -C $(MLX_DIR) CC="cc -std=gnu17"
else
	$(MAKE) -C $(MLX_DIR)
endif

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean
	-$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME) $(NAME_BONUS)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

-include $(DEP)

.PHONY: all bonus clean fclean re
