/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:44 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:44 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	free_visited(int **visited, int height)
{
	int	i;

	i = 0;
	while (i < height)
		free(visited[i++]);
	free(visited);
}

static int	check_borders(int **visited, t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (i < map->height)
	{
		if (visited[i][0] || visited[i][map->width - 1])
		{
			free_visited(visited, map->height);
			return (print_error("Map is not closed by walls"));
		}
		i++;
	}
	j = 0;
	while (j < map->width)
	{
		if (visited[0][j] || visited[map->height - 1][j])
		{
			free_visited(visited, map->height);
			return (print_error("Map is not closed by walls"));
		}
		j++;
	}
	return (0);
}

static int	**allocate_visited(t_map *map)
{
	int	**visited;
	int	i;
	int	j;

	visited = malloc(sizeof(int *) * map->height);
	if (!visited)
		return (NULL);
	i = 0;
	while (i < map->height)
	{
		visited[i] = malloc(sizeof(int) * map->width);
		if (!visited[i])
			return (NULL);
		j = 0;
		while (j < map->width)
		{
			visited[i][j] = 0;
			j++;
		}
		i++;
	}
	return (visited);
}

int	check_map_closed(t_map *map, int start_x, int start_y)
{
	int			**visited;
	t_flood		flood;

	visited = allocate_visited(map);
	if (!visited)
		return (-1);
	flood.grid = map->grid;
	flood.visited = visited;
	flood.width = map->width;
	flood.height = map->height;
	flood_fill(&flood, start_x, start_y);
	if (check_borders(visited, map) == -1)
		return (-1);
	free_visited(visited, map->height);
	return (0);
}
