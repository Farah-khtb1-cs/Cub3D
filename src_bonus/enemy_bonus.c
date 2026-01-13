/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:41:11 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:41:11 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	handle_enemy_chase(t_game *game, t_sprite *s, double dx, double dy)
{
	double	move_step;
	double	nx;
	double	ny;
	double	m;

	move_step = 0.02;
	nx = s->x + (dx / s->dist_to_player) * move_step;
	ny = s->y + (dy / s->dist_to_player) * move_step;
	m = 0.2;
	if (!check_wall(game, nx + m, s->y) && !check_wall(game, nx - m, s->y))
		s->x = nx;
	if (!check_wall(game, s->x, ny + m) && !check_wall(game, s->x, ny - m))
		s->y = ny;
	s->state = 1;
}

static void	update_enemy(t_game *game, t_sprite *s, int *attack_timer)
{
	double	dx;
	double	dy;

	if (s->type == 0 && s->state != 3)
	{
		dx = game->player.pos_x - s->x;
		dy = game->player.pos_y - s->y;
		s->dist_to_player = sqrt(dx * dx + dy * dy);
		if (s->dist_to_player < 5.0 && s->dist_to_player > 1.0)
			handle_enemy_chase(game, s, dx, dy);
		else if (s->dist_to_player <= 1.0)
		{
			if (++(*attack_timer) % 10 == 0 && game->player.hp > 0)
				game->player.hp -= 1;
			s->state = 2;
		}
		else
			s->state = 0;
	}
}

void	update_enemies(t_game *game)
{
	t_sprite	*s;
	static int	attack_timer = 0;

	s = game->sprites;
	while (s)
	{
		update_enemy(game, s, &attack_timer);
		s = s->next;
	}
}

void	draw_sprites(t_game *game)
{
	t_sprite	*s;
	double		inv;
	double		tr[2];
	int			dat[3];

	s = game->sprites;
	while (s)
	{
		if (s->state != 3)
		{
			inv = 1.0 / (game->player.plane_x * game->player.dir_y
					- game->player.dir_x * game->player.plane_y);
			tr[0] = inv * (game->player.dir_y * (s->x - game->player.pos_x)
					- game->player.dir_x * (s->y - game->player.pos_y));
			tr[1] = inv * (-game->player.plane_y * (s->x - game->player.pos_x)
					+ game->player.plane_x * (s->y - game->player.pos_y));
			dat[0] = (int)((SCREEN_WIDTH / 2) * (1 + tr[0] / tr[1]));
			dat[1] = abs((int)(SCREEN_HEIGHT / tr[1]));
			dat[2] = -dat[1] / 2 + SCREEN_HEIGHT / 2;
			draw_sprite_pixels(game, s, dat[0] - dat[1] / 2, dat[2]);
		}
		s = s->next;
	}
}
