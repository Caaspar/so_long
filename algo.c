/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 11:24:51 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/06 12:09:57 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

//				 x-1
//				  y
//
//			 x	  x		 x
//			y-1	  y		y+1
//
//				 x+1
//				  y

char	**map_copy(t_game *game)
{
	int	i;
	int	size;

	i = 0;
	size = 0;
	while (game->map[size])
		size++;
	game->map_cpy = malloc(sizeof(char *) * (size + 1));
	if (!game->map_cpy)
		return (0);
	while (game->map[i])
	{
		game->map_cpy[i] = ft_strdup(game->map[i]);
		if (!game->map_cpy[i])
		{
			free_char2(game->map_cpy);
			return (0);
		}
		i++;
	}
	game->map_cpy[i] = NULL;
	return (game->map_cpy);
}

void	flood_fill(int x, int y, char **map, t_game *game)
{
	if (x < 0 || y < 0 || x >= game->rows || y >= game->column
		|| map[y][x] == '1' || map[y][x] == 'V' || map[y][x] == 'L')
		return ;
	if (map[y][x] == 'E')
	{
		map[y][x] = 'V';
		return ;
	}
	map[y][x] = 'V';
	flood_fill(x + 1, y, map, game);
	flood_fill(x - 1, y, map, game);
	flood_fill(x, y + 1, map, game);
	flood_fill(x, y - 1, map, game);
}

int	verify_map(t_game *game)
{
	int		x;
	int		y;

	y = 0;
	location_p(game->map, game);
	game->map_cpy = map_copy(game);
	if (!game->map_cpy)
		return (0);
	flood_fill(game->x, game->y, game->map_cpy, game);
	while (game->map_cpy[y])
	{
		x = 0;
		while (game->map_cpy[y][x])
		{
			if (game->map_cpy[y][x] == 'C' || game->map_cpy[y][x] == 'E')
			{
				free_char2(game->map_cpy);
				return (error("\033[31mNo way to end the map here\033[0m\n"), 0);
			}
			x++;
		}
		y++;
	}
	free_char2(game->map_cpy);
	return (1);
}
