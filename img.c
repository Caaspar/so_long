/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   img.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 13:59:17 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/06 14:21:33 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	print_img(t_game *game, void *img, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win, img, game->img.width * x,
		game->img.height * y);
}

void	path(t_game *game)
{
	game->img.width = 48;
	game->img.height = 48;
	game->img.background = "./textures/background.xpm";
	game->img.items = "./textures/items.xpm";
	game->img.exit = "./textures/exit.xpm";
	game->img.player_front = "./textures/player_front.xpm";
	game->img.player_back = "./textures/player_back.xpm";
	game->img.player_left = "./textures/player_left.xpm";
	game->img.player_right = "./textures/player_right.xpm";
	game->img.wall = "./textures/wall.xpm";
	game->img.lava = "./textures/lava.xpm";
}

void	set_img(t_game *game)
{
	path(game);
	game->img.img_background = mlx_xpm_file_to_image(game->mlx,
			game->img.background, &(game->img.width), &(game->img.height));
	game->img.img_items = mlx_xpm_file_to_image(game->mlx, game->img.items,
			&(game->img.width), &(game->img.height));
	game->img.img_exit = mlx_xpm_file_to_image(game->mlx, game->img.exit,
			&(game->img.width), &(game->img.height));
	game->img.img_player_front = mlx_xpm_file_to_image(game->mlx,
			game->img.player_front, &(game->img.width), &(game->img.height));
	game->img.img_player_back = mlx_xpm_file_to_image(game->mlx,
			game->img.player_back, &(game->img.width), &(game->img.height));
	game->img.img_player_left = mlx_xpm_file_to_image(game->mlx,
			game->img.player_left, &(game->img.width), &(game->img.height));
	game->img.img_player_right = mlx_xpm_file_to_image(game->mlx,
			game->img.player_right, &(game->img.width), &(game->img.height));
	game->img.img_wall = mlx_xpm_file_to_image(game->mlx, game->img.wall,
			&(game->img.width), &(game->img.height));
	game->img.img_lava = mlx_xpm_file_to_image(game->mlx, game->img.lava,
			&(game->img.width), &(game->img.height));
	if (!(game->img.img_background) || !(game->img.img_exit)
		|| !(game->img.img_items) || !(game->img.img_lava)
		|| !(game->img.img_wall) || !(game->img.img_player_back)
		|| !(game->img.img_player_front) || !(game->img.img_player_left)
		|| !(game->img.img_player_right))
		no_parsing(game);
}

void	design_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == '1')
				print_img(game, game->img.img_wall, x, y);
			else if (game->map[y][x] == '0')
				print_img(game, game->img.img_background, x, y);
			else if (game->map[y][x] == 'E')
				print_img(game, game->img.img_exit, x, y);
			else if (game->map[y][x] == 'P')
				print_img(game, game->img.img_player_front, x, y);
			else if (game->map[y][x] == 'C')
				print_img(game, game->img.img_items, x, y);
			else if (game->map[y][x] == 'L')
				print_img(game, game->img.img_lava, x, y);
			x++;
		}
		y++;
	}
}
