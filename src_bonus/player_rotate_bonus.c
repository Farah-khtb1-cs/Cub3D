/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotate_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:43:17 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:43:17 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	rotate_vector(double *x, double *y, double speed)
{
	double	old_x;

	old_x = *x;
	*x = *x * cos(speed) - *y * sin(speed);
	*y = old_x * sin(speed) + *y * cos(speed);
}

void	rotate_view(t_game *game, double speed)
{
	rotate_vector(&game->player.dir_x, &game->player.dir_y, speed);
	rotate_vector(&game->player.plane_x, &game->player.plane_y, speed);
}

void	rotate_player(t_game *game)
{
	if (game->key_left)
		rotate_view(game, -ROT_SPEED);
	if (game->key_right)
		rotate_view(game, ROT_SPEED);
}
