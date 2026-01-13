/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:41:25 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:41:25 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	handle_tile(t_game *game, int i, int j)
{
	char	c;

	c = game->map.grid[i][j];
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		init_player(game, j, i, c);
		game->player.hp = PLAYER_MAX_HP;
		game->player.ammo = PLAYER_START_AMMO;
		game->map.grid[i][j] = '0';
	}
	else if (c == 'X')
	{
		add_sprite(game, j, i, 0);
		game->map.grid[i][j] = '0';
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
			handle_tile(game, i, j);
	}
}

static int	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (write(2, "Error\nFailed to initialize MLX\n", 31), -1);
	game->win = mlx_new_window(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT, "cub3D");
	if (!game->win)
		return (write(2, "Error\nFailed to create window\n", 30), -1);
	game->img.img = mlx_new_image(game->mlx, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!game->img.img)
		return (write(2, "Error\nFailed to create image\n", 29), -1);
	game->img.addr = mlx_get_data_addr(game->img.img, &game->img.bits_per_pixel,
			&game->img.line_length, &game->img.endian);
	if (load_all_textures(game) == -1)
		return (-1);
	return (0);
}

int	init_game(t_game *game, char *map_file)
{
	if (init_game_struct(game) == -1)
		return (-1);
	init_door_offsets(game);
	game->player.fire_anim = 0;
	if (parse_map(game, map_file) == -1)
		return (-1);
	find_player_position(game);
	if (init_mlx(game) == -1)
		return (-1);
	return (0);
}
