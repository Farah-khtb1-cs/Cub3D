/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:38:47 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:38:47 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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

void	draw_textured_wall(t_game *game, int x, t_ray *ray, t_tex_data *tex)
{
	int				y;
	int				tex_y;
	double			step;
	double			tex_pos;
	unsigned int	color;

	step = 1.0 * game->textures[tex->num].height / ray->line_height;
	tex_pos = (ray->draw_start - SCREEN_HEIGHT / 2
			+ ray->line_height / 2) * step;
	y = ray->draw_start;
	while (y < ray->draw_end)
	{
		tex_y = (int)tex_pos & (game->textures[tex->num].height - 1);
		tex_pos += step;
		color = get_texture_pixel(&game->textures[tex->num], tex->x, tex_y);
		my_mlx_pixel_put(&game->img, x, y, color);
		y++;
	}
}
