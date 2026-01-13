/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:40:57 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:40:57 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	draw_ceiling_floor(t_game *game, int x, int y_start, t_ray *ray)
{
	int	y;

	(void)y_start;
	y = 0;
	while (y < ray->draw_start)
	{
		my_mlx_pixel_put(&game->img, x, y, game->map.ceiling_color);
		y++;
	}
	y = ray->draw_end;
	while (y < SCREEN_HEIGHT)
	{
		my_mlx_pixel_put(&game->img, x, y, game->map.floor_color);
		y++;
	}
}

static t_img	*get_wall_texture(t_game *game, t_ray *ray, t_tex_data *tex)
{
	if (ray->hit_char == 'D' || ray->hit_char == 'O')
		return (&game->bonus_textures[2]);
	return (&game->textures[tex->num]);
}

void	draw_textured_wall(t_game *game, int x, t_ray *ray, t_tex_data *tex)
{
	int				y;
	int				t_y;
	double			step;
	double			t_pos;
	t_img			*texture;

	texture = get_wall_texture(game, ray, tex);
	step = 1.0 * texture->height / ray->line_height;
	t_pos = (ray->draw_start - SCREEN_HEIGHT / 2
			+ ray->line_height / 2) * step;
	y = ray->draw_start;
	while (y < ray->draw_end)
	{
		t_y = (int)t_pos & (texture->height - 1);
		t_pos += step;
		my_mlx_pixel_put(&game->img, x, y,
			get_texture_pixel(texture, tex->x, t_y));
		y++;
	}
}
