/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:39:42 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:39:42 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S'
		|| c == 'E' || c == 'W' || c == ' ');
}

void	flood_fill(t_flood *flood, int x, int y)
{
	if (x < 0 || y < 0 || x >= flood->width || y >= flood->height)
		return ;
	if (flood->visited[y][x] || flood->grid[y][x] == '1'
		|| flood->grid[y][x] == ' ')
		return ;
	flood->visited[y][x] = 1;
	flood_fill(flood, x + 1, y);
	flood_fill(flood, x - 1, y);
	flood_fill(flood, x, y + 1);
	flood_fill(flood, x, y - 1);
}

static int	check_chars_and_player(t_map *map, int *player_pos)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = -1;
	while (++i < map->height)
	{
		j = -1;
		while (++j < map->width)
		{
			if (!is_valid_char(map->grid[i][j]))
				return (print_error("Invalid character in map"));
			if (map->grid[i][j] == 'N' || map->grid[i][j] == 'S'
				|| map->grid[i][j] == 'E' || map->grid[i][j] == 'W')
			{
				count++;
				player_pos[0] = j;
				player_pos[1] = i;
			}
		}
	}
	return (count);
}

int	validate_map(t_map *map)
{
	int	player_pos[2];
	int	count;

	count = check_chars_and_player(map, player_pos);
	if (count == -1)
		return (-1);
	if (count != 1)
		return (print_error("Map must contain exactly one player"));
	return (check_map_closed(map, player_pos[0], player_pos[1]));
}
