/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:50 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:50 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	draw_player_on_minimap(t_game *game, int offset_x)
{
	int	center_x;
	int	center_y;
	int	i;
	int	j;

	center_x = offset_x + (int)(game->player.pos_x * 12);
	center_y = 10 + (int)(game->player.pos_y * 12);
	i = -2;
	while (i <= 2)
	{
		j = -2;
		while (j <= 2)
		{
			my_mlx_pixel_put(&game->img, center_x + j, center_y + i, COLOR_RED);
			j++;
		}
		i++;
	}
}

static void	draw_tile(t_game *game, int draw_x, int draw_y, int color)
{
	int	i;
	int	j;
	int	scale;

	scale = 12;
	i = 0;
	while (i < scale - 1)
	{
		j = 0;
		while (j < scale - 1)
		{
			if (color != 0x00000000)
				my_mlx_pixel_put(&game->img, draw_x + j, draw_y + i, color);
			j++;
		}
		i++;
	}
}

void	draw_minimap(t_game *game)
{
	int	x;
	int	y;
	int	color;
	int	scale;
	int	off_x;

	scale = 12;
	off_x = 10;
	y = -1;
	while (++y < game->map.height)
	{
		x = -1;
		while (++x < game->map.width)
		{
			if (game->map.grid[y][x] == '1')
				color = 0x00444444;
			else if (game->map.grid[y][x] == 'D')
				color = COLOR_YELLOW;
			else
				color = 0x00AAAAAA * (game->map.grid[y][x] != ' ');
			draw_tile(game, off_x + x * scale, 10 + y * scale, color);
		}
	}
	draw_player_on_minimap(game, off_x);
}
