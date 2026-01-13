/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:38 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:38 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S'
		|| c == 'E' || c == 'W' || c == ' '
		|| c == 'D' || c == 'X');
}

static int	is_walkable(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W'
		|| c == 'D' || c == 'X' || c == 'O');
}

static int	check_tile_enclosure(t_map *map, int x, int y)
{
	if (x <= 0 || y <= 0 || x >= map->width - 1 || y >= map->height - 1)
		return (-1);
	if (map->grid[y - 1][x] == ' ' || map->grid[y + 1][x] == ' '
		|| map->grid[y][x - 1] == ' ' || map->grid[y][x + 1] == ' ')
		return (-1);
	return (0);
}

static int	check_player(t_map *map, int i, int j, int *player_count)
{
	if (!is_valid_char(map->grid[i][j]))
		return (print_error("Invalid character in map"));
	if (map->grid[i][j] == 'N' || map->grid[i][j] == 'S'
		|| map->grid[i][j] == 'E' || map->grid[i][j] == 'W')
		(*player_count)++;
	if (is_walkable(map->grid[i][j]))
	{
		if (check_tile_enclosure(map, j, i) == -1)
			return (print_error("Map is not closed by walls"));
	}
	return (0);
}

int	validate_map(t_map *map)
{
	int	i;
	int	j;
	int	p_cnt;

	p_cnt = 0;
	i = -1;
	while (++i < map->height)
	{
		j = -1;
		while (++j < map->width)
		{
			if (check_player(map, i, j, &p_cnt) == -1)
				return (-1);
		}
	}
	if (p_cnt != 1)
		return (print_error("Map must contain exactly one player"));
	return (0);
}
