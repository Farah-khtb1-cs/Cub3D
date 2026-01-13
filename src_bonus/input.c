/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:41:54 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:41:54 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	mouse_move(int x, int y, t_game *game)
{
	int		delta;
	double	sens;

	(void)y;
	sens = 0.005;
	delta = x - (SCREEN_WIDTH / 2);
	if (delta == 0)
		return (0);
	rotate_view(game, delta * sens);
	mlx_mouse_move(game->mlx, game->win, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
	return (0);
}

static void	key_press_move(int keycode, t_game *game)
{
	if (keycode == KEY_W || keycode == 65362)
		game->key_w = 1;
	if (keycode == KEY_S || keycode == 65364)
		game->key_s = 1;
	if (keycode == KEY_A)
		game->key_a = 1;
	if (keycode == KEY_D)
		game->key_d = 1;
	if (keycode == KEY_LEFT)
		game->key_left = 1;
	if (keycode == KEY_RIGHT)
		game->key_right = 1;
}

int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	key_press_move(keycode, game);
	if (keycode == KEY_E)
		handle_door_interaction(game);
	if (keycode == KEY_SPACE)
		game->player.is_firing = 1;
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	if (keycode == KEY_W || keycode == 65362)
		game->key_w = 0;
	if (keycode == KEY_S || keycode == 65364)
		game->key_s = 0;
	if (keycode == KEY_A)
		game->key_a = 0;
	if (keycode == KEY_D)
		game->key_d = 0;
	if (keycode == KEY_LEFT)
		game->key_left = 0;
	if (keycode == KEY_RIGHT)
		game->key_right = 0;
	if (keycode == KEY_SPACE)
		game->player.is_firing = 0;
	return (0);
}
