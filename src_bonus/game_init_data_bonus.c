/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init_data_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:41:16 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:41:16 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	init_door_offsets(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < 200)
	{
		x = 0;
		while (x < 200)
		{
			game->door_offsets[y][x] = 0.0;
			x++;
		}
		y++;
	}
}

static void	init_textures_null(t_game *game)
{
	int	i;

	i = -1;
	while (++i < 4)
		game->textures[i].img = NULL;
	i = -1;
	while (++i < 12)
		game->bonus_textures[i].img = NULL;
}

int	init_game_struct(t_game *game)
{
	game->mlx = NULL;
	game->win = NULL;
	game->img.img = NULL;
	game->map.grid = NULL;
	game->map.north_texture = NULL;
	game->map.south_texture = NULL;
	game->map.west_texture = NULL;
	game->map.east_texture = NULL;
	game->key_w = 0;
	game->key_a = 0;
	game->key_s = 0;
	game->key_d = 0;
	game->key_left = 0;
	game->key_right = 0;
	game->z_buffer = malloc(sizeof(double) * SCREEN_WIDTH);
	if (!game->z_buffer)
		return (print_error("Memory allocation failed"), -1);
	init_textures_null(game);
	game->sprites = NULL;
	return (0);
}
