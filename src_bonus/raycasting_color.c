/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_color.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmezher <bmezher@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:54:52 by bmezher           #+#    #+#             */
/*   Updated: 2025/12/29 14:54:52 by bmezher          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	get_wall_type_color(char wall_type)
{
	if (wall_type == '1')
		return (COLOR_RED);
	else if (wall_type == '2')
		return (COLOR_GREEN);
	else if (wall_type == '3')
		return (COLOR_BLUE);
	else if (wall_type == '4')
		return (COLOR_YELLOW);
	else if (wall_type == '5')
		return (COLOR_CYAN);
	else if (wall_type == '6')
		return (COLOR_MAGENTA);
	else if (wall_type == '7')
		return (0x00FFA500);
	else if (wall_type == '8')
		return (0x00800080);
	else
		return (COLOR_WHITE);
}

int	get_wall_color(t_game *game, t_ray *ray)
{
	int		color;
	char	wall_type;

	wall_type = game->map.grid[ray->map_y][ray->map_x];
	color = get_wall_type_color(wall_type);
	if (ray->side == 1)
		color = (color >> 1) & 0x7F7F7F;
	return (color);
}
