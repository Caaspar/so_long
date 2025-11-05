/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/28 10:42:50 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/05 15:20:04 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	player_pos(t_game *game, int new_x, int new_y)
{
	if (new_y == game->y + 1)
		print_img(game, game->img.img_player_front, game->x, new_y);
	if (new_y == game->y - 1)
		print_img(game, game->img.img_player_back, game->x, new_y);
	if (new_x == game->x - 1)
		print_img(game, game->img.img_player_left, new_x, game->y);
	if (new_x == game->x + 1)
		print_img(game, game->img.img_player_right, new_x, game->y);
	ft_printf("\033[32mThis is your %d move\033[0m 🐾\n", ++game->moves);
}

void	get_item(t_game *game, int new_x, int new_y)
{
	game->items++;
	print_img(game, game->img.img_background, game->x, game->y);
	player_pos(game, new_x, new_y);
	game->map[new_y][new_x] = '0';
	ft_printf("\033[34mYou got %d/%d bay !\033[0m\n", game->items,
		game->count_items);
}

void	player_move(t_game *game, int direction, int position)
{
	int		new_x;
	int		new_y;
	char	next_pos;

	new_x = game->x;
	new_y = game->y;
	if (position == 'y')
		new_y += direction;
	else if (position == 'x')
		new_x += direction;
	next_pos = game->map[new_y][new_x];
	if (next_pos == '1')
		return ;
	if (next_pos == 'E' && game->items != game->count_items)
	{
		ft_printf("\033[33mYou have to eat all ");
		ft_printf("the berries before joining Ash !\033[0m\n");
		return ;
	}
	print_img(game, game->img.img_background, game->x, game->y);
	player_pos(game, new_x, new_y);
	if (next_pos == 'C')
		get_item(game, new_x, new_y);
	game->x = new_x;
	game->y = new_y;
}
