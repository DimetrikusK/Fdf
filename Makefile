# ************************************************************************** #
#                                                                            #
#                                                        :::      ::::::::   #
#   Makefile                                           :+:      :+:    :+:   #
#                                                    +:+ +:+         +:+     #
#   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        #
#                                                +#+#+#+#+#+   +#+           #
#   Created: 2020/05/09 19:47:36 by dtaisha           #+#    #+#             #
#   Updated: 2020/07/05 19:51:15 by dtaisha          ###   ########lyon.fr   #
#                                                                            #
# ************************************************************************** #

NAME = fdf

FLAGS = -g -Wall -Wextra -Werror
GRAF_FLAGS = -framework OpenGL -framework AppKit

SRC_DIRECTORY = ./code_src/
SRC_FILES = main.c connect.c errors.c file_validation.c hooks_and_deals.c \
			image_creation.c read_file.c write_list.c tear_down.c color.c \
			text_menu.c draw_line.c projection.c presets.c allocation.c \
			counters.c

SRC = $(addprefix $(SRC_DIRECTORY), $(SRC_FILES))

OBJ = $(SRC:.c=.o)

HEADER_DIRECTORY = ./headers/
HEADER_FILE = fdf.h

HEADER = $(addprefix $(HEADER_DIRECTORY), $(HEADER_FILES))

LIBFT_DIRECTORY = ./libft/
LIBFT = $(LIBFT_DIRECTORY)libft.a

MINILIBX_DIRECTORY = ./minilibx_macos/
MINILIBX = $(MINILIBX_DIRECTORY)libmlx.a

INCLUDES = -I $(LIBFT_DIRECTORY) -I $(MINILIBX_DIRECTORY) -I $(HEADER_DIRECTORY)

LIBS = -L $(LIBFT_DIRECTORY) -lft -L $(MINILIBX_DIRECTORY) -lmlx -lm

.PHONY: all, clean, fclean, re

all: $(NAME)

$(NAME):$(LIBFT) $(MINILIBX) $(OBJ)
	gcc $(OBJ) -o $(NAME) $(LIBS) $(GRAF_FLAGS)
	@echo "------------fdf compiled!---------------"

$(OBJ): %.o: %.c $(HEADER)
	gcc $(FLAGS) -c $< -o $@ $(INCLUDES)

$(LIBFT):
	make -C $(LIBFT_DIRECTORY)

$(MINILIBX):
	make -C $(MINILIBX_DIRECTORY)

clean:
	make -C $(LIBFT_DIRECTORY) clean
	make -C $(MINILIBX_DIRECTORY) clean
	rm -f $(OBJ)
	@echo "fdf clean done"

fclean: clean
	rm -f $(LIBFT)
	rm -f $(MINILIBX)
	rm -f $(NAME)
	@echo "fdf fclean done"

re: fclean all