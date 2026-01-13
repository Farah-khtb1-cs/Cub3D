/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move_utils_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:43:11 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:43:11 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	check_wall(t_game *game, double x, double y)
{
	int	map_x;
	int	map_y;

	map_x = (int)x;
	map_y = (int)y;
	if (map_x < 0 || map_x >= game->map.width || map_y < 0
		|| map_y >= game->map.height)
		return (1);
	if (game->map.grid[map_y][map_x] == '1'
		|| game->map.grid[map_y][map_x] == 'D')
		return (1);
	return (0);
}

int	is_valid_position(t_game *game, double x, double y)
{
	double	m;

	m = 0.1;
	if (check_wall(game, x + m, y))
		return (0);
	if (check_wall(game, x - m, y))
		return (0);
	if (check_wall(game, x, y + m))
		return (0);
	if (check_wall(game, x, y - m))
		return (0);
	return (1);
}
