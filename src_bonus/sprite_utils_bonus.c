/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:43:56 by fel-khat          #+#    #+#             */
/*   Updated: 2025/12/29 14:43:56 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	init_sprite_data(t_sprite *new, int type)
{
	new->type = type;
	new->hp = 0;
	if (type == 0)
		new->hp = 100;
	new->texture_id = 1;
	if (type == 0)
		new->texture_id = 0;
	new->state = 0;
	new->dist_to_player = 0;
	new->next = NULL;
}

void	add_sprite(t_game *game, double x, double y, int type)
{
	t_sprite	*new;
	t_sprite	*curr;

	new = malloc(sizeof(t_sprite));
	if (!new)
		return ;
	new->x = x + 0.5;
	new->y = y + 0.5;
	init_sprite_data(new, type);
	if (!game->sprites)
		game->sprites = new;
	else
	{
		curr = game->sprites;
		while (curr->next)
			curr = curr->next;
		curr->next = new;
	}
}

void	free_sprites(t_game *game)
{
	t_sprite	*curr;
	t_sprite	*next;

	curr = game->sprites;
	while (curr)
	{
		next = curr->next;
		free(curr);
		curr = next;
	}
	game->sprites = NULL;
}
