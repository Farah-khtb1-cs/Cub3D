/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_reader.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:19 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:19 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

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

static char	*process_buffer(int fd, char *line, int *len)
{
	char	buffer[2];
	int		bytes;

	bytes = read(fd, buffer, 1);
	while (bytes > 0)
	{
		if (buffer[0] == '\n')
			break ;
		if (buffer[0] != '\r')
		{
			buffer[1] = '\0';
			line = append_char_to_line(line, buffer[0], *len);
			if (!line)
				return (NULL);
			(*len)++;
		}
		bytes = read(fd, buffer, 1);
	}
	if (bytes == 0 && *len == 0)
		return (free(line), NULL);
	return (line);
}

char	*read_line(int fd)
{
	char	*line;
	int		len;

	line = malloc(1);
	if (!line)
		return (NULL);
	line[0] = '\0';
	len = 0;
	return (process_buffer(fd, line, &len));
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
