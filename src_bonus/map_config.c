/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_config.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:08 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:08 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	parse_rgb(char *line, int *color)
{
	char	*ptr;
	int		r;
	int		g;
	int		b;

	ptr = line;
	while (*ptr == ' ' || *ptr == '\t')
		ptr++;
	r = ft_atoi(ptr);
	while (*ptr && *ptr != ',')
		ptr++;
	if (*ptr != ',')
		return (-1);
	ptr++;
	g = ft_atoi(ptr);
	while (*ptr && *ptr != ',')
		ptr++;
	if (*ptr != ',')
		return (-1);
	ptr++;
	b = ft_atoi(ptr);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (-1);
	*color = create_rgb(r, g, b);
	return (0);
}

int	parse_texture(char *line, char **texture)
{
	char	*path;
	int		fd;

	path = trim_whitespace(line);
	if (ft_strlen(path) == 0)
		return (print_error("Empty texture path"));
	if (*texture)
		free(*texture);
	*texture = ft_strdup(path);
	if (!*texture)
		return (print_error("Memory allocation failed"));
	fd = open(*texture, O_RDONLY);
	if (fd < 0)
	{
		free(*texture);
		*texture = NULL;
		return (print_error("Texture file not found"));
	}
	close(fd);
	return (0);
}

static int	parse_config_texture(char *trimmed, t_map *map)
{
	if (trimmed[0] == 'N' && trimmed[1] == 'O'
		&& (trimmed[2] == ' ' || trimmed[2] == '\t'))
		return (parse_texture(trimmed + 2, &map->north_texture));
	else if (trimmed[0] == 'S' && trimmed[1] == 'O'
		&& (trimmed[2] == ' ' || trimmed[2] == '\t'))
		return (parse_texture(trimmed + 2, &map->south_texture));
	else if (trimmed[0] == 'W' && trimmed[1] == 'E'
		&& (trimmed[2] == ' ' || trimmed[2] == '\t'))
		return (parse_texture(trimmed + 2, &map->west_texture));
	else if (trimmed[0] == 'E' && trimmed[1] == 'A'
		&& (trimmed[2] == ' ' || trimmed[2] == '\t'))
		return (parse_texture(trimmed + 2, &map->east_texture));
	return (1);
}

int	parse_config_line(char *line, t_map *map)
{
	char	*trimmed;
	int		result;

	trimmed = trim_whitespace(line);
	if (ft_strlen(trimmed) < 2)
		return (0);
	result = parse_config_texture(trimmed, map);
	if (result != 1)
		return (result);
	if (trimmed[0] == 'F' && (trimmed[1] == ' ' || trimmed[1] == '\t'))
		return (parse_rgb(trimmed + 1, &map->floor_color));
	else if (trimmed[0] == 'C' && (trimmed[1] == ' ' || trimmed[1] == '\t'))
		return (parse_rgb(trimmed + 1, &map->ceiling_color));
	return (0);
}

int	check_config_complete(t_map *map)
{
	if (!map->north_texture)
		return (print_error("Missing North texture (NO)"));
	if (!map->south_texture)
		return (print_error("Missing South texture (SO)"));
	if (!map->west_texture)
		return (print_error("Missing West texture (WE)"));
	if (!map->east_texture)
		return (print_error("Missing East texture (EA)"));
	if (map->floor_color == -1)
		return (print_error("Missing floor color (F)"));
	if (map->ceiling_color == -1)
		return (print_error("Missing ceiling color (C)"));
	return (0);
}
