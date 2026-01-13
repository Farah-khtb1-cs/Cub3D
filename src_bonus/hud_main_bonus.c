/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_main_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmezher <bmezher@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:54:47 by bmezher           #+#    #+#             */
/*   Updated: 2025/12/29 14:54:47 by bmezher          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	render_hud_bar(t_game *game)
{
	int		f_w;

	f_w = (int)(200 * game->player.hp / PLAYER_MAX_HP);
	if (f_w < 0)
		f_w = 0;
	if (f_w > 200)
		f_w = 200;
	draw_health_bar(game, f_w);
	draw_logo(game);
	if (game->player.fire_anim > 0)
		draw_weapon(game, &game->bonus_textures[3]);
	else
		draw_weapon(game, &game->bonus_textures[1]);
}

void	render_hud_text(t_game *game)
{
	char	hp_str[20];
	char	ammo_str[20];

	sprintf(hp_str, "HP: %d", game->player.hp);
	sprintf(ammo_str, "AMMO: %d", game->player.ammo);
	mlx_string_put(game->mlx, game->win, 20, SCREEN_HEIGHT - 60,
		0xFFFFFF, hp_str);
	mlx_string_put(game->mlx, game->win, 20, SCREEN_HEIGHT - 40,
		0xFFFFFF, ammo_str);
}
