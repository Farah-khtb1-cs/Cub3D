/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:39:00 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:39:00 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void	init_game_keys(t_game *game)
{
	int	i;

	game->mlx = NULL;
	game->win = NULL;
	game->map.grid = NULL;
	game->key_w = 0;
	game->key_a = 0;
	game->key_s = 0;
	game->key_d = 0;
	game->key_left = 0;
	game->key_right = 0;
	i = 0;
	while (i < 4)
	{
		game->textures[i].img = NULL;
		i++;
	}
}

static void	find_player_position(t_game *game)
{
	int	i;
	int	j;

	i = -1;
	while (++i < game->map.height)
	{
		j = -1;
		while (++j < game->map.width)
		{
			if (game->map.grid[i][j] == 'N' || game->map.grid[i][j] == 'S'
				|| game->map.grid[i][j] == 'E'
				|| game->map.grid[i][j] == 'W')
			{
				init_player(game, j, i, game->map.grid[i][j]);
				game->map.grid[i][j] = '0';
			}
		}
	}
}

static int	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (write(2, "Error\nFailed to initialize MLX\n", 32), -1);
	game->win = mlx_new_window(game->mlx, SCREEN_WIDTH,
			SCREEN_HEIGHT, "cub3D");
	if (!game->win)
		return (write(2, "Error\nFailed to create window\n", 31), -1);
	game->img.img = mlx_new_image(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!game->img.img)
		return (write(2, "Error\nFailed to create image\n", 30), -1);
	game->img.addr = mlx_get_data_addr(game->img.img,
			&game->img.bits_per_pixel, &game->img.line_length,
			&game->img.endian);
	if (load_all_textures(game) == -1)
		return (-1);
	return (0);
}

int	init_game(t_game *game, char *map_file)
{
	init_game_keys(game);
	if (parse_map(game, map_file) == -1)
		return (-1);
	find_player_position(game);
	if (init_mlx(game) == -1)
		return (-1);
	return (0);
}
