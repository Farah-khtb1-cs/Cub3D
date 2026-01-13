/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_loader.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:44:01 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:44:01 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	load_texture(t_game *game, t_img *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(game->mlx, path,
			&texture->width, &texture->height);
	if (!texture->img)
	{
		write(2, "Error\n", 6);
		write(2, "Failed to load texture: ", 24);
		write(2, path, ft_strlen(path));
		write(2, "\n", 1);
		return (-1);
	}
	texture->addr = mlx_get_data_addr(texture->img,
			&texture->bits_per_pixel, &texture->line_length,
			&texture->endian);
	if (!texture->addr)
	{
		mlx_destroy_image(game->mlx, texture->img);
		return (-1);
	}
	return (0);
}

static int	load_bonus_textures(t_game *game)
{
	if (load_texture(game, &game->bonus_textures[0],
			"textures/last-choice.xpm") == -1)
		return (-1);
	if (load_texture(game, &game->bonus_textures[1],
			"textures/last-choice1.xpm") == -1)
		return (-1);
	if (load_texture(game, &game->bonus_textures[2],
			"textures/door.xpm") == -1)
		return (-1);
	if (load_texture(game, &game->bonus_textures[3],
			"textures/last-choice-fire.xpm") == -1)
		return (-1);
	if (load_texture(game, &game->bonus_textures[4],
			"textures/logo_42.xpm") == -1)
		return (-1);
	return (0);
}

int	load_all_textures(t_game *game)
{
	if (load_texture(game, &game->textures[0],
			game->map.north_texture) == -1)
		return (-1);
	if (load_texture(game, &game->textures[1],
			game->map.south_texture) == -1)
		return (-1);
	if (load_texture(game, &game->textures[2],
			game->map.west_texture) == -1)
		return (-1);
	if (load_texture(game, &game->textures[3],
			game->map.east_texture) == -1)
		return (-1);
	return (load_bonus_textures(game));
}

void	free_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (game->textures[i].img)
			mlx_destroy_image(game->mlx, game->textures[i].img);
		i++;
	}
	i = 0;
	while (i < 10)
	{
		if (game->bonus_textures[i].img)
			mlx_destroy_image(game->mlx, game->bonus_textures[i].img);
		i++;
	}
}

int	get_texture_pixel(t_img *texture, int x, int y)
{
	char	*pixel;

	if (x < 0 || x >= texture->width || y < 0 || y >= texture->height)
		return (0);
	pixel = texture->addr + (y * texture->line_length
			+ x * (texture->bits_per_pixel / 8));
	return (*(int *)pixel);
}
