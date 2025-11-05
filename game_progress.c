/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_progress.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 13:59:42 by valentinobi       #+#    #+#             */
/*   Updated: 2025/03/05 14:09:38 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	no_parsing(t_game *game)
{
	destroy_image_protected(game, game->img.img_background);
	destroy_image_protected(game, game->img.img_exit);
	destroy_image_protected(game, game->img.img_items);
	destroy_image_protected(game, game->img.img_lava);
	destroy_image_protected(game, game->img.img_player_back);
	destroy_image_protected(game, game->img.img_player_front);
	destroy_image_protected(game, game->img.img_player_left);
	destroy_image_protected(game, game->img.img_player_right);
	destroy_image_protected(game, game->img.img_wall);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	if (game->map)
		free_game(game);
	exit(0);
}

int	defeat(t_game *game)
{
	destroy_image_protected(game, game->img.img_background);
	destroy_image_protected(game, game->img.img_exit);
	destroy_image_protected(game, game->img.img_items);
	destroy_image_protected(game, game->img.img_lava);
	destroy_image_protected(game, game->img.img_player_back);
	destroy_image_protected(game, game->img.img_player_front);
	destroy_image_protected(game, game->img.img_player_left);
	destroy_image_protected(game, game->img.img_player_right);
	destroy_image_protected(game, game->img.img_wall);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	ft_printf("\033[31m********************************************\033[0m\n");
	ft_printf("\033[31m**      WOW.... YOU LOOSE GG........      **\033[0m\n");
	ft_printf("\033[31m**             TRY AGAIN !                **\033[0m\n");
	ft_printf("\033[31m**                                        **\033[0m\n");
	ft_printf("\033[31m**           ...............              **\033[0m\n");
	ft_printf("\033[31m**          .... TRY AGAIN !!!            **\033[0m\n");
	ft_printf("\033[31m********************************************\033[0m\n");
	if (game->map)
		free_game(game);
	exit(0);
}

int	win(t_game *game)
{
	destroy_image_protected(game, game->img.img_background);
	destroy_image_protected(game, game->img.img_exit);
	destroy_image_protected(game, game->img.img_items);
	destroy_image_protected(game, game->img.img_lava);
	destroy_image_protected(game, game->img.img_player_back);
	destroy_image_protected(game, game->img.img_player_front);
	destroy_image_protected(game, game->img.img_player_left);
	destroy_image_protected(game, game->img.img_player_right);
	destroy_image_protected(game, game->img.img_wall);
	mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	ft_printf("\033[36m********************************************\033[0m\n");
	ft_printf("\033[35m**         CONGRATULATIONS !!!!!!!        **\033[0m\n");
	ft_printf("\033[36m**                                        **\033[0m\n");
	ft_printf("\033[35m**            YOU ARE SO GOOD             **\033[0m\n");
	ft_printf("\033[35m**        I'M PROUD OF YOU ! 20/20        **\033[0m\n");
	ft_printf("\033[36m**                                        **\033[0m\n");
	ft_printf("\033[35m**  🫡​ 🫡 🫡​ 🫡 ​🫡​ 🫡​ 🫡 ​🫡​ 🫡 ​🫡​ 🫡​ 🫡   **\033[0m\n");
	ft_printf("\033[36m********************************************\033[0m\n");
	if (game->map)
		free_game(game);
	exit(0);
}
