/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 10:55:49 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/05 14:42:25 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	ft_sochr(char *str, char *s)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (str[i] == '\0' && s[j] == '\0')
		return (1);
	while (str[i])
	{
		while (str[i + j] == s[j] && str[i + j] && s[j])
			j++;
		if (s[j] == '\0' && str[i + j] == '\0')
			return (1);
		else
			j = 0;
		i++;
	}
	return (0);
}

void	*error(char *tmp)
{
	write(2, "\033[31mError\033[0m\n", 16);
	write(2, tmp, ft_strlen(tmp));
	return (0);
}

void	free_game(t_game *game)
{
	int	i;

	i = 0;
	if (game == NULL)
		return ;
	while (game->map[i])
	{
		free(game->map[i]);
		i++;
	}
	free(game->map);
}

void	free_char2(char **s)
{
	int	i;

	i = 0;
	if (s == NULL)
		return ;
	while (s[i])
	{
		free(s[i]);
		i++;
	}
	free (s);
}

void	destroy_image_protected(t_game *game, void *img)
{
	if (img)
		mlx_destroy_image(game->mlx, img);
}
