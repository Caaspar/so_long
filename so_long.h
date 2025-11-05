/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 17:25:03 by cgerner           #+#    #+#             */
/*   Updated: 2025/03/07 10:40:06 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "minilibx-linux/mlx.h"
# include "Libft/libft.h"
# include <stdlib.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <string.h>
# include <X11/keysym.h>
# include <X11/X.h>

# define FRONT +1
# define BACK -1
# define LEFT -1
# define RIGHT +1

typedef struct img_s
{
	void	*img_background;
	void	*img_player_front;
	void	*img_player_back;
	void	*img_player_left;
	void	*img_player_right;
	void	*img_wall;
	void	*img_items;
	void	*img_exit;
	void	*img_lava;
	int		height;
	int		width;
	char	*background;
	char	*player_front;
	char	*player_back;
	char	*player_left;
	char	*player_right;
	char	*wall;
	char	*items;
	char	*exit;
	char	*lava;
}			t_img;

typedef struct s_game
{
	void			*win;
	void			*mlx;
	int				fd;
	int				items;
	int				column;
	int				rows;
	int				x;
	int				y;
	int				moves;
	int				count_items;
	int				count_exit;
	int				count_player;
	char			**map;
	char			**map_cpy;
	t_img			img;
}					t_game;

//algo.c
char	**map_copy(t_game *game);
void	flood_fill(int x, int y, char **map, t_game *game);
int		verify_map(t_game *game);
//game_progress.c
int		no_parsing(t_game *game);
int		defeat(t_game *game);
int		win(t_game *game);
//img.c
void	print_img(t_game *game, void *img, int x, int y);
void	path(t_game *game);
void	set_img(t_game *game);
void	design_map(t_game *game);
//move.c
void	player_pos(t_game *game, int new_x, int new_y);
void	get_item(t_game *game, int new_x, int new_y);
void	player_move(t_game *game, int direction, int position);
//parsing_map.c
char	**reading_map(char **argv, t_game *game);
int		is_rectangle(char **line);
void	location_p(char **loc, t_game *game);
char	**parsing(char **argv, t_game *game);
//parsing_map2.c
int		check_line(char **line, char wall);
int		check_column(char **column, char wall, t_game *game);
int		check_ifvalid(t_game *game);
int		count_value(t_game *game);
//utils.c
int		ft_sochr(char *str, char *s);
void	*error(char *tmp);
void	free_game(t_game *game);
void	free_char2(char **s);
void	destroy_image_protected(t_game *game, void *img);
//utils2.c
char	*join(char *s1, char *s2);
void	error_fd(int value);

#endif