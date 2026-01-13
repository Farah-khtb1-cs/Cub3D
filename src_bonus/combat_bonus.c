/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   combat_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:40:49 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:40:49 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	handle_hit_result(t_sprite *s)
{
	if (s->hp <= 0)
		s->state = 3;
}

static int	check_hit_range(t_game *game, t_sprite *s, double tr_x, double tr_y)
{
	int	sc_x;
	int	sp_w;

	sc_x = (int)((SCREEN_WIDTH / 2) * (1 + tr_x / tr_y));
	sp_w = abs((int)(SCREEN_HEIGHT / tr_y));
	if (SCREEN_WIDTH / 2 >= sc_x - sp_w / 2
		&& SCREEN_WIDTH / 2 <= sc_x + sp_w / 2)
	{
		if (tr_y < game->z_buffer[SCREEN_WIDTH / 2] + 0.5)
		{
			s->hp -= 100;
			handle_hit_result(s);
			return (1);
		}
	}
	return (0);
}

static int	perform_hit_check(t_game *game, t_sprite *s)
{
	double	spr_x;
	double	spr_y;
	double	inv_det;
	double	tr_x;
	double	tr_y;

	spr_x = s->x - game->player.pos_x;
	spr_y = s->y - game->player.pos_y;
	inv_det = 1.0 / (game->player.plane_x * game->player.dir_y
			- game->player.dir_x * game->player.plane_y);
	tr_x = inv_det * (game->player.dir_y * spr_x - game->player.dir_x * spr_y);
	tr_y = inv_det * (-game->player.plane_y * spr_x + game->player.plane_x
			* spr_y);
	if (tr_y > 0.1)
		return (check_hit_range(game, s, tr_x, tr_y));
	return (0);
}

void	fire_weapon(t_game *game)
{
	t_sprite	*s;

	if (game->player.ammo <= 0)
		return ;
	game->player.ammo--;
	game->player.fire_anim = 4;
	s = game->sprites;
	while (s)
	{
		if (s->type == 0 && s->state != 3)
		{
			if (perform_hit_check(game, s))
				return ;
		}
		s = s->next;
	}
}

void	handle_door_interaction(t_game *game)
{
	double	ch_x;
	double	ch_y;
	int		m_x;
	int		m_y;

	ch_x = game->player.pos_x + game->player.dir_x * 1.0;
	ch_y = game->player.pos_y + game->player.dir_y * 1.0;
	m_x = (int)ch_x;
	m_y = (int)ch_y;
	if (m_x >= 0 && m_x < game->map.width && m_y >= 0
		&& m_y < game->map.height)
	{
		if (game->map.grid[m_y][m_x] == 'D')
			game->map.grid[m_y][m_x] = 'O';
		else if (game->map.grid[m_y][m_x] == 'O')
		{
			if ((int)game->player.pos_x != m_x
				|| (int)game->player.pos_y != m_y)
				game->map.grid[m_y][m_x] = 'D';
		}
	}
}
