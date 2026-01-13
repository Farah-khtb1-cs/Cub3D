/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:44:21 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:44:22 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "minilibx-linux/mlx.h"
# include <math.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <math.h>

# define SCREEN_WIDTH 1280
# define SCREEN_HEIGHT 720
# define TILE_SIZE 64
# define MOVE_SPEED 0.1
# define ROT_SPEED 0.05
# define FOV 0.66

/* Key Codes (Linux/WSL) */
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

/* Colors */
# define COLOR_RED 0x00FF0000
# define COLOR_GREEN 0x0000FF00
# define COLOR_BLUE 0x000000FF
# define COLOR_YELLOW 0x00FFFF00
# define COLOR_CYAN 0x0000FFFF
# define COLOR_MAGENTA 0x00FF00FF
# define COLOR_WHITE 0x00FFFFFF

/* Texture data structure for drawing */
typedef struct s_tex_data
{
	int		num;
	int		x;
	double	wall_x;
}	t_tex_data;

/* Flood fill structure for map validation */
typedef struct s_flood
{
	char	**grid;
	int		**visited;
	int		width;
	int		height;
}	t_flood;

/* Player structure */
typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

/* Ray structure */
typedef struct s_ray
{
	double	camera_x;
	double	dir_x;
	double	dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	perp_wall_dist;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
	int		line_height;
	int		draw_start;
	int		draw_end;
}	t_ray;

/* Map structure */
typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
	char	*north_texture;
	char	*south_texture;
	char	*west_texture;
	char	*east_texture;
	int		floor_color;
	int		ceiling_color;
}	t_map;

/* Image structure */
typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}	t_img;

/* Game structure */
typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_map		map;
	t_player	player;
	t_img		img;
	t_img		textures[4];
	int			key_w;
	int			key_a;
	int			key_s;
	int			key_d;
	int			key_left;
	int			key_right;
}	t_game;

/* Initialization */
int		init_game(t_game *game, char *map_file);
int		parse_map(t_game *game, char *filename);
void	init_player(t_game *game, double x, double y, char direction);

/* Map Parsing & Validation */
int		is_valid_char(char c);
int		validate_map(t_map *map);
int		check_map_closed(t_map *map, int start_x, int start_y);
void	free_map(t_map *map);
int		print_error(char *msg);
char	*ft_strncpy(char *dest, const char *src, size_t n);
char	*trim_whitespace(char *str);
int		get_max_width(char **grid, int height);
void	normalize_map_width(t_map *map);
char	*read_line(int fd);
int		count_map_lines(int fd);
int		check_config_complete(t_map *map);
int		parse_config_line(char *line, t_map *map);

/* Raycasting */
void	cast_rays(t_game *game);
void	init_ray(t_game *game, t_ray *ray, int x);
void	perform_dda(t_game *game, t_ray *ray);
void	calculate_wall_height(t_ray *ray);
int		get_wall_color(t_game *game, t_ray *ray);
void	flood_fill(t_flood *flood, int x, int y);

/* Player movement */
void	move_player(t_game *game);
void	move_forward(t_game *game);
void	move_backward(t_game *game);
void	move_left(t_game *game);
void	move_right(t_game *game);
void	rotate_player(t_game *game);

/* Graphics */
void	my_mlx_pixel_put(t_img *img, int x, int y, int color);
void	draw_vertical_line(t_game *game, int x, t_ray *ray);
void	render_frame(t_game *game);
void	draw_ceiling_floor(t_game *game, int x, int y_start, t_ray *ray);
void	draw_textured_wall(t_game *game, int x, t_ray *ray, t_tex_data *tex);

/* Input handling */
int		key_press(int keycode, t_game *game);
int		key_release(int keycode, t_game *game);
int		close_game(t_game *game);

/* Texture loading */
int		load_texture(t_game *game, t_img *texture, char *path);
int		load_all_textures(t_game *game);
void	free_textures(t_game *game);
int		get_texture_pixel(t_img *texture, int x, int y);

/* Utilities */
int		create_rgb(int r, int g, int b);
char	*ft_strdup(const char *s);
char	**ft_split(char const *s, char c);
int		ft_atoi(const char *str);
size_t	ft_strlen(const char *s);
void	cleanup_game(t_game *game);

#endif
