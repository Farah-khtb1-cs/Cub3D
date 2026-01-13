/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_reader.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:39:33 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:39:33 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static char	*append_char_to_line(char *line, char c, int len)
{
	char	*temp;

	temp = malloc(len + 2);
	if (!temp)
		return (free(line), NULL);
	if (len > 0)
		ft_strncpy(temp, line, len);
	temp[len] = c;
	temp[len + 1] = '\0';
	free(line);
	return (temp);
}

char	*read_line(int fd)
{
	char	*line;
	char	buffer[2];
	int		bytes;
	int		len;

	line = malloc(1);
	if (!line)
		return (NULL);
	line[0] = '\0';
	len = 0;
	bytes = read(fd, buffer, 1);
	while (bytes > 0)
	{
		if (buffer[0] == '\n')
			break ;
		buffer[1] = '\0';
		line = append_char_to_line(line, buffer[0], len);
		if (!line)
			return (NULL);
		len++;
		bytes = read(fd, buffer, 1);
	}
	if (bytes == 0 && len == 0)
		return (free(line), NULL);
	return (line);
}

int	count_map_lines(int fd)
{
	int		count;
	char	*line;

	count = 0;
	line = read_line(fd);
	while (line != NULL)
	{
		count++;
		free(line);
		line = read_line(fd);
	}
	return (count);
}

void	free_map(t_map *map)
{
	int	i;

	if (map->grid)
	{
		i = 0;
		while (i < map->height)
		{
			free(map->grid[i]);
			i++;
		}
		free(map->grid);
	}
	if (map->north_texture)
		free(map->north_texture);
	if (map->south_texture)
		free(map->south_texture);
	if (map->west_texture)
		free(map->west_texture);
	if (map->east_texture)
		free(map->east_texture);
}
