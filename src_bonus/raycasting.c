/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:43:46 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:43:46 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	check_wall_hit(t_game *game, t_ray *ray)
{
	char	c;

	if (ray->map_x < 0 || ray->map_x >= game->map.width
		|| ray->map_y < 0 || ray->map_y >= game->map.height)
		return (1);
	c = game->map.grid[ray->map_y][ray->map_x];
	if (c != '0')
	{
		ray->hit_char = c;
		return (1);
	}
	return (0);
}

static int	check_door_pass(t_game *game, t_ray *ray)
{
	double	w_x;
	char	c;

	if (!ray->hit)
		return (0);
	if (ray->map_x < 0 || ray->map_x >= game->map.width
		|| ray->map_y < 0 || ray->map_y >= game->map.height)
		return (1);
	c = game->map.grid[ray->map_y][ray->map_x];
	if (c == 'D' || c == 'O')
	{
		if (ray->side == 0)
			w_x = game->player.pos_y + ray->perp_wall_dist * ray->dir_y;
		else
			w_x = game->player.pos_x + ray->perp_wall_dist * ray->dir_x;
		w_x -= floor(w_x);
		if (w_x < game->door_offsets[ray->map_y % 200][ray->map_x % 200])
			return (0);
	}
	return (1);
}

static void	step_dda(t_ray *ray)
{
	if (ray->side_dist_x < ray->side_dist_y)
	{
		ray->side_dist_x += ray->delta_dist_x;
		ray->map_x += ray->step_x;
		ray->side = 0;
	}
	else
	{
		ray->side_dist_y += ray->delta_dist_y;
		ray->map_y += ray->step_y;
		ray->side = 1;
	}
}

void	perform_dda(t_game *game, t_ray *ray)
{
	ray->hit = 0;
	while (ray->hit == 0)
	{
		step_dda(ray);
		if (ray->side == 0)
			ray->perp_wall_dist = (ray->map_x - game->player.pos_x
					+ (1 - ray->step_x) / 2.0) / ray->dir_x;
		else
			ray->perp_wall_dist = (ray->map_y - game->player.pos_y
					+ (1 - ray->step_y) / 2.0) / ray->dir_y;
		ray->hit = check_wall_hit(game, ray);
		if (ray->hit)
			ray->hit = check_door_pass(game, ray);
	}
}
