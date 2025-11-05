/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 12:51:04 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/07 11:04:01 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

//str est initialise avec la 1ere ligne du fichier. Tant que tmp contient une
//ligne du fichier, on libere la memoire de tmp a chaque iteration. Puis, on lit
//une nouvelle ligne, qui sera ajoute a str. Enfin, result prends le resultat
//en enlevant les '\n' de chaque ligne 
char	**reading_map(char **argv, t_game *game)
{
	char	*tmp;
	char	*str;
	char	**result;

	game->fd = open(argv[1], O_RDONLY);
	if (game->fd == -1)
		error_fd(1);
	tmp = ft_strdup("");
	str = get_next_line(game->fd);
	while (tmp)
	{
		free(tmp);
		tmp = get_next_line(game->fd);
		if (!tmp)
			break ;
		str = join(str, tmp);
	}
	result = ft_split(str, '\n');
	if (!result)
	{
		free(result);
		exit(1);
	}
	close(game->fd);
	return (free(str), result);
}

int	is_rectangle(char **line)
{
	int		y;
	size_t	line2;

	y = 1;
	line2 = ft_strlen(line[0]);
	while (line[y])
	{
		if (line2 != ft_strlen(line[y]))
		{
			error("\033[31mIt must be a rectangle\033[0m\n");
			return (0);
		}
		y++;
	}
	return (1);
}

void	location_p(char **loc, t_game *game)
{
	int		i;
	int		j;

	i = 0;
	while (loc[i])
	{
		j = 0;
		while (loc[i][j])
		{
			if (loc[i][j] == 'P')
			{
				game->x = j;
				game->y = i;
			}
			j++;
		}
		i++;
	}
}

char	**parsing(char **argv, t_game *game)
{
	if (ft_strrchr(argv[1], '/'))
	{
		if (ft_strlen(ft_strrchr(argv[1], '/') + 1) < 5)
			return (error("\033[31mMap is wrong\033[0m\n"));
	}
	if (ft_sochr(argv[1], ".ber") == 0)
		return (error("\033[31mThe map must end with .ber\033[0m\n"));
	game->map = reading_map(argv, game);
	if (game->map == 0)
	{
		error("\033[31mCan't read the map\033[0m\n");
		return (0);
	}
	if (!check_line(game->map, '1') || !check_column(game->map, '1', game)
		|| !is_rectangle(game->map) || !count_value(game)
		|| !check_ifvalid(game) || !verify_map(game))
	{
		no_parsing(game);
		return (0);
	}
	return (game->map);
}
