/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/05 12:51:49 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/07 10:39:57 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	*join(char *s1, char *s2)
{
	int		i;
	int		j;
	char	*str;

	i = -1;
	j = 0;
	if (!s1 || !s2)
		return (NULL);
	str = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
		return (NULL);
	while (s1[++i] != '\0')
		str[j++] = s1[i];
	free (s1);
	i = -1;
	while (s2[++i] != '\0')
		str[j++] = s2[i];
	str[j] = '\0';
	return (str);
}

void	error_fd(int value)
{
	if (value == 1)
	{
		perror("\033[31mfile cannot open\033[0m");
		exit(EXIT_FAILURE);
	}
}
