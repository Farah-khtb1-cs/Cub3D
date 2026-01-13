/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:13 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:13 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	skip_lines(int fd, int lines_to_skip)
{
	char	*line;
	int		skip;

	skip = 0;
	while (skip < lines_to_skip)
	{
		line = read_line(fd);
		if (line == NULL)
			return (-1);
		free(line);
		skip++;
	}
	return (0);
}

static int	parse_map_grid(int fd, t_map *map, int map_start_line)
{
	char	*line;
	int		i;

	if (skip_lines(fd, map_start_line) == -1)
		return (-1);
	map->grid = malloc(sizeof(char *) * (map->height + 1));
	if (!map->grid)
		return (print_error("Memory allocation failed"));
	i = 0;
	line = read_line(fd);
	while (i < map->height && line != NULL)
	{
		map->grid[i++] = line;
		line = read_line(fd);
	}
	map->grid[i] = NULL;
	map->width = get_max_width(map->grid, map->height);
	normalize_map_width(map);
	return (0);
}

static int	handle_config_line(char *line, t_map *map, int *config_done)
{
	if (ft_strlen(trim_whitespace(line)) == 0)
	{
		free(line);
		return (0);
	}
	if (line[0] == '1' || line[0] == '0' || line[0] == ' ')
	{
		*config_done = 1;
		free(line);
		return (1);
	}
	if (parse_config_line(line, map) == -1)
	{
		free(line);
		return (-1);
	}
	free(line);
	return (0);
}

static int	parse_config(int fd, t_map *map, int *line_count)
{
	char	*line;
	int		config_done;
	int		ret;

	*line_count = 0;
	config_done = 0;
	line = read_line(fd);
	while (line != NULL)
	{
		(*line_count)++;
		ret = handle_config_line(line, map, &config_done);
		if (ret == 1)
			break ;
		if (ret == -1)
			return (-1);
		line = read_line(fd);
	}
	if (!config_done)
		return (print_error("No map found"));
	return (check_config_complete(map));
}

int	parse_map(t_game *game, char *filename)
{
	int	fd;
	int	line_count;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (print_error("Cannot open map file"));
	if (parse_config(fd, &game->map, &line_count) == -1)
		return (close(fd), -1);
	close(fd);
	fd = open(filename, O_RDONLY);
	game->map.height = count_map_lines(fd) - (line_count - 1);
	if (game->map.height <= 0)
		return (close(fd), print_error("Invalid map"));
	close(fd);
	fd = open(filename, O_RDONLY);
	if (parse_map_grid(fd, &game->map, line_count - 1) == -1)
		return (close(fd), -1);
	close(fd);
	return (validate_map(&game->map));
}
