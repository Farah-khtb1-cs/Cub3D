/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:41:41 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:41:41 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	draw_weapon_pixel(t_game *game, t_img *tex, int *vars, double sc)
{
	int	tx;
	int	ty;
	int	col;

	tx = (int)(vars[4] / sc);
	ty = (int)(vars[3] / sc);
	col = get_texture_pixel(tex, tx, ty);
	if ((col & 0x00FFFFFF) != 0)
		my_mlx_pixel_put(&game->img, vars[1] + vars[4], vars[2] + vars[3], col);
}

void	draw_weapon(t_game *game, t_img *tex)
{
	double	sc;
	int		v[5];

	if (!tex->img)
		return ;
	sc = (double)SCREEN_HEIGHT / 3.0 / tex->height;
	v[0] = (int)(tex->width * sc);
	v[1] = (SCREEN_WIDTH - v[0]) / 2;
	v[2] = SCREEN_HEIGHT - (int)(tex->height * sc);
	v[3] = -1;
	while (++(v[3]) < (int)(tex->height * sc))
	{
		v[4] = -1;
		while (++(v[4]) < v[0])
			draw_weapon_pixel(game, tex, v, sc);
	}
}

static void	draw_logo_pixel(t_game *game, t_img *logo, int x, int y)
{
	int	col;
	int	lx;
	int	ly;

	lx = SCREEN_WIDTH / 2 - logo->width / 2;
	ly = SCREEN_HEIGHT / 2 - logo->height / 2;
	col = get_texture_pixel(logo, x, y);
	if ((col & 0x00FFFFFF) != 0)
		my_mlx_pixel_put(&game->img, lx + x, ly + y, col);
}

void	draw_logo(t_game *game)
{
	t_img	*logo;
	int		x;
	int		y;

	logo = &game->bonus_textures[4];
	if (!logo->img)
		return ;
	y = 0;
	while (y < logo->height)
	{
		x = 0;
		while (x < logo->width)
		{
			draw_logo_pixel(game, logo, x, y);
			x++;
		}
		y++;
	}
}

void	draw_health_bar(t_game *game, int f_w)
{
	int	i;
	int	j;
	int	col;

	i = -1;
	while (++i < 10)
	{
		j = -1;
		while (++j < 200)
		{
			if (j < f_w)
				col = COLOR_GREEN;
			else
				col = COLOR_RED;
			my_mlx_pixel_put(&game->img, 20 + j, SCREEN_HEIGHT - 80 + i, col);
		}
	}
}
