/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 11:10:34 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/07 11:37:35 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_line(char **line, char wall)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (line[0][j])
	{
		if (line[0][j] != wall)
			return (error("\033[31mA line is not a wall !\033[0m\n"), 0);
		j++;
	}
	while (line[i])
		i++;
	j = 0;
	while (line[i - 1][j])
	{
		if (line[i - 1][j] != wall)
			return (error("\033[31mA line is not a wall !\033[0m\n"), 0);
		j++;
	}
	return (1);
}

int	check_column(char **column, char wall, t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (column[i])
	{
		j = 0;
		while (column[i][j])
			j++;
		if (column[i][0] != wall || column[i][j - 1] != wall)
		{
			error("\033[31mA column is not a wall !\033[0m\n");
			return (0);
		}
		i++;
	}
	game->rows = j;
	game->column = i;
	return (1);
}

int	check_ifvalid(t_game *game)
{
	int	x;
	int	y;

	x = 0;
	while (game->map[x])
	{
		y = 0;
		while (game->map[x][y])
		{
			if (game->map[x][y] != '1' && game->map[x][y] != '0'
				&& game->map[x][y] != 'C' && game->map[x][y] != 'E'
				&& game->map[x][y] != 'P' && game->map[x][y] != 'L')
			{
				error("\033[31mA value on the map is incorrect !\033[0m\n");
				return (0);
			}
			y++;
		}
		x++;
	}
	return (1);
}

int	count_value(t_game *game)
{
	int	x;
	int	y;

	x = -1;
	while (game->map[++x])
	{
		y = 0;
		while (game->map[x][y])
		{
			if (game->map[x][y] == 'C')
				game->count_items += 1;
			if (game->map[x][y] == 'E')
				game->count_exit += 1;
			if (game->map[x][y] == 'P')
				game->count_player += 1;
			y++;
		}
	}
	if (game->count_items < 1 || game->count_exit != 1
		|| game->count_player != 1)
	{
		error("\033[31mWe must have at least 1 coin and one exit/player\033[0m\n");
		return (0);
	}
	return (1);
}
