/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_draw_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:43:52 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:43:52 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	draw_sprite_col(t_game *game, t_img *tex, int *vars)
{
	int	tex_x;
	int	tex_y;
	int	color;
	int	j;
	int	y;

	j = vars[2];
	while (j < vars[3])
	{
		y = vars[1] + j;
		tex_x = (int)(vars[4] * tex->width / vars[5]);
		tex_y = (int)(j * tex->height / vars[6]);
		color = get_texture_pixel(tex, tex_x, tex_y);
		if ((color & 0x00FFFFFF) != 0)
			my_mlx_pixel_put(&game->img, vars[0] + vars[4], y, color);
		j++;
	}
}

void	draw_sprite_pixels(t_game *g, t_sprite *s, int dx, int dy)
{
	int		vars[7];
	t_img	*tex;

	tex = &g->bonus_textures[s->texture_id];
	vars[5] = abs((int)(SCREEN_HEIGHT / s->dist_to_player));
	vars[6] = vars[5];
	vars[2] = 0;
	if (dy < 0)
		vars[2] = -dy;
	vars[3] = vars[6];
	if (dy + vars[6] > SCREEN_HEIGHT)
		vars[3] = SCREEN_HEIGHT - dy;
	vars[0] = dx;
	vars[1] = dy;
	vars[4] = 0;
	if (dx < 0)
		vars[4] = -dx;
	while (vars[4] < vars[5] && vars[0] + vars[4] < SCREEN_WIDTH)
	{
		if (g->z_buffer[vars[0] + vars[4]] > s->dist_to_player)
			draw_sprite_col(g, tex, vars);
		vars[4]++;
	}
}
