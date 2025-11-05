/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 17:32:50 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/07 11:37:55 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	on_keypress(int keysym, t_game *game)
{
	if (keysym == XK_w || keysym == XK_z)
		player_move(game, BACK, 'y');
	if (keysym == XK_s)
		player_move(game, FRONT, 'y');
	if (keysym == XK_a || keysym == XK_q)
		player_move(game, LEFT, 'x');
	if (keysym == XK_d)
		player_move(game, RIGHT, 'x');
	if (keysym == XK_Escape)
		no_parsing(game);
	if (game->map[game->y][game->x] == 'L')
		defeat(game);
	if (game->map[game->y][game->x] == 'E' && game->items == game->count_items)
		win(game);
	return (0);
}

//mlx_key_hook sera appele a chaque fois qu'une touche sera pressee.
//mlx_hook : code 17 est utilise pour fermer la fenetre (clique sur la croix)
//mlx_loop : Demarre la boucle de la minilibx, l'affichage sera mis a jour en
//continu. Tant que la fenetre est ouverte et que le joueur continue de jouer,
//la boucle continue de tourner.
int	main(int argc, char **argv)
{
	t_game	game;

	game = (t_game){0};
	if (argc == 2)
	{
		game.mlx = mlx_init();
		if (!game.mlx)
			return (0);
		parsing(argv, &game);
		if (game.map != NULL)
		{
			game.win = mlx_new_window(game.mlx,
					48 * game.rows, 48 * game.column, "So_long");
			set_img(&game);
			design_map(&game);
			mlx_key_hook(game.win, &on_keypress, &game);
			mlx_hook(game.win, 17, 0, &no_parsing, &game);
			mlx_loop(game.mlx);
		}
		no_parsing(&game);
	}
	else
		ft_printf("\033[31mNumber of arguments is incorrect\033[0m\n");
	return (0);
}
