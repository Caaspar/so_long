# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/10 17:16:04 by cgerner           #+#    #+#              #
#    Updated: 2025/03/05 12:58:12 by cgerner          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

HEADER = so_long.h

SRCS = so_long.c algo.c game_progress.c parsing_map.c parsing_map2.c utils.c \
	   img.c move.c utils2.c

CFLAGS = -Wall -Wextra -Werror -g3

MLX_FLAGS = -lXext -lX11 -L./minilibx-linux -lmlx -L./Libft 

LIBFT = Libft/libft.a

MLX = /minilibx-linux/libmlx.a

MY_OBJECTS = $(SRCS:.c=.o)

.c.o:
	@$(CC) $(CFLAGS) -c -o $@ $<

$(NAME): $(MY_OBJECTS)
	@make -sC minilibx-linux/
	@make -sC Libft/
	@$(CC) $(CFLAGS) -o $(NAME) $(MY_OBJECTS) $(MLX_FLAGS) Libft/libft.a

all: $(NAME)

clean:
	@make clean -sC Libft/
	@rm -f $(MY_OBJECTS)

fclean: clean
	@make fclean -sC Libft/
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re