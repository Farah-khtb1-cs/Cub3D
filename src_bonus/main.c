/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:01 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:01 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	update_doors(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map.height)
	{
		x = -1;
		while (++x < game->map.width)
		{
			if (game->map.grid[y][x] == 'O' && game->door_offsets[y][x] < 1.0)
				game->door_offsets[y][x] += 0.05;
			else if (game->map.grid[y][x] == 'D'
				&& game->door_offsets[y][x] > 0.0)
				game->door_offsets[y][x] -= 0.05;
		}
		y++;
	}
}

int	game_loop(t_game *game)
{
	move_player(game);
	rotate_player(game);
	update_enemies(game);
	if (game->player.fire_anim > 0)
		game->player.fire_anim--;
	update_doors(game);
	render_frame(game);
	if (game->player.is_firing)
	{
		fire_weapon(game);
		game->player.is_firing = 0;
	}
	if (game->player.hp <= 0)
		close_game(game);
	draw_sprites(game);
	draw_minimap(game);
	render_hud_bar(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img.img, 0, 0);
	render_hud_text(game);
	return (0);
}

static int	check_extension(char *filename)
{
	size_t	len;

	len = ft_strlen(filename);
	if (len < 5)
		return (0);
	if (filename[len - 4] != '.' || filename[len - 3] != 'c'
		|| filename[len - 2] != 'u' || filename[len - 1] != 'b')
		return (0);
	return (1);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (write(2, "Usage: ./cub3D <map.cub>\n", 25), 1);
	if (!check_extension(argv[1]))
		return (write(2, "Error\nMap must have .cub extension\n", 36), 1);
	if (init_game(&game, argv[1]) == -1)
		return (cleanup_game(&game), 1);
	mlx_hook(game.win, 2, 1L << 0, key_press, &game);
	mlx_hook(game.win, 3, 1L << 1, key_release, &game);
	mlx_hook(game.win, 6, 1L << 6, mouse_move, &game);
	mlx_hook(game.win, 17, 0, close_game, &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_loop(game.mlx);
	return (0);
}
