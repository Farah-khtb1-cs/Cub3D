/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmezher <bmezher@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:54:14 by bmezher           #+#    #+#             */
/*   Updated: 2025/12/29 14:54:14 by bmezher          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
		return ;
	dst = img->addr + (y * img->line_length + x
			* (img->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void	calculate_texture(t_game *game, t_ray *ray, t_tex_data *tex)
{
	if (ray->side == 0)
		tex->wall_x = game->player.pos_y + ray->perp_wall_dist * ray->dir_y;
	else
		tex->wall_x = game->player.pos_x + ray->perp_wall_dist * ray->dir_x;
	tex->wall_x -= floor(tex->wall_x);
	if (ray->hit_char == 'D')
	{
		tex->num = 2;
		return ;
	}
	if (ray->side == 0)
	{
		if (ray->dir_x > 0)
			tex->num = 3;
		else
			tex->num = 2;
	}
	else
	{
		if (ray->dir_y > 0)
			tex->num = 1;
		else
			tex->num = 0;
	}
}

void	calculate_tex_x(t_game *game, t_ray *ray, t_tex_data *tex)
{
	tex->x = (int)(tex->wall_x * (double)game->textures[tex->num].width);
	if ((ray->side == 0 && ray->dir_x < 0)
		|| (ray->side == 1 && ray->dir_y > 0))
		tex->x = game->textures[tex->num].width - tex->x - 1;
}

void	draw_vertical_line(t_game *game, int x, t_ray *ray)
{
	int			y;
	t_tex_data	tex;

	y = 0;
	draw_ceiling_floor(game, x, y, ray);
	calculate_texture(game, ray, &tex);
	calculate_tex_x(game, ray, &tex);
	draw_textured_wall(game, x, ray, &tex);
}

void	render_frame(t_game *game)
{
	cast_rays(game);
}
