/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:42:30 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:42:30 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	print_error(char *msg)
{
	write(2, "Error\n", 6);
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
	return (-1);
}

char	*ft_strncpy(char *dest, const char *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && src[i])
	{
		dest[i] = src[i];
		i++;
	}
	while (i < n)
	{
		dest[i] = '\0';
		i++;
	}
	return (dest);
}

char	*trim_whitespace(char *str)
{
	char	*end;

	while (*str == ' ' || *str == '\t')
		str++;
	if (*str == '\0')
		return (str);
	end = str + ft_strlen(str) - 1;
	while (end > str && (*end == ' ' || *end == '\t' || *end == '\n'
			|| *end == '\r'))
		end--;
	*(end + 1) = '\0';
	return (str);
}

int	get_max_width(char **grid, int height)
{
	int	max_width;
	int	i;
	int	len;

	max_width = 0;
	i = 0;
	while (i < height)
	{
		len = ft_strlen(grid[i]);
		if (len > max_width)
			max_width = len;
		i++;
	}
	return (max_width);
}

void	normalize_map_width(t_map *map)
{
	int		i;
	int		j;
	int		len;
	char	*new_line;

	i = 0;
	while (i < map->height)
	{
		len = ft_strlen(map->grid[i]);
		if (len < map->width)
		{
			new_line = malloc(map->width + 1);
			if (!new_line)
				return ;
			j = -1;
			while (++j < len)
				new_line[j] = map->grid[i][j];
			while (j < map->width)
				new_line[j++] = ' ';
			new_line[map->width] = '\0';
			free(map->grid[i]);
			map->grid[i] = new_line;
		}
		i++;
	}
}
