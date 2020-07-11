# ************************************************************************** #
#                                                                            #
#                                                        :::      ::::::::   #
#   Makefile                                           :+:      :+:    :+:   #
#                                                    +:+ +:+         +:+     #
#   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        #
#                                                +#+#+#+#+#+   +#+           #
#   Created: 2020/05/09 19:47:36 by dtaisha           #+#    #+#             #
#   Updated: 2020/07/11 15:28:26 by dtaisha          ###   ########lyon.fr   #
#                                                                            #
# ************************************************************************** #

NAME = fdf

CC = gcc
FLAGS = -Wall -Wextra -Werror
GRAF_FLAGS = -framework OpenGL -framework AppKit

LIBS = -L $(LIBFT_DIR) -lft -L $(MINILIBX_DIR) -lmlx -lm $(GRAF_FLAGS)
INCLUDES = -I $(LIBFT_DIR) -I $(MINILIBX_DIR) -I $(H_DIR)

LIBFT = $(LIBFT_DIR)libft.a
LIBFT_DIR = ./libft/
LIBFT_H = $(LIBFT_DIR)

MINILIBX = $(MINILIBX_DIR)libmlx.a
MINILIBX_DIR = ./minilibx_macos/
MINILIBX_H = $(MINILIBX_DIR)

H_FILE = fdf.h
H_DIR = ./headers/
HEADER = $(addprefix $(H_DIR), $(H_FILE))

SRC_DIR = ./code_src/
SRC_FILES = main.c connect.c errors.c file_validation.c hooks_and_deals.c \
			image_creation.c read_file.c write_list.c tear_down.c color.c \
			text_menu.c draw_line.c projection.c presets.c allocation.c \
			counters.c
SRC = $(addprefix $(SRC_DIR), $(SRC_FILES))

OBJ_DIR = ./code_src/objects/
OBJ_FILES = $(patsubst %.c, %.o, $(SRC_FILES))
OBJ	= $(addprefix $(OBJ_DIR), $(OBJ_FILES))

.PHONY: all, clean, fclean, re

all: $(NAME)

$(NAME): $(LIBFT) $(MINILIBX) $(OBJ_DIR) $(OBJ)
	@$(CC) $(FLAGS) $(LIBS) $(INCLUDES) $(OBJ) -o $(NAME)
	@echo "------------fdf compiled!---------------"

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)%.o : $(SRC_DIR)%.c $(HEADER)
	@$(CC) $(FLAGS) -c $(INCLUDES) $< -o $@

$(LIBFT):
	@$(MAKE) -sC $(LIBFT_DIR)
	@echo "------------make libft finish------------"

$(MINILIBX):
	@$(MAKE) -sC $(MINILIBX_DIR)
	@echo "------------make minilibx finish------------"

clean:
	@$(MAKE) -sC $(LIBFT_DIR) clean
	@$(MAKE) -sC $(MINILIBX_DIR) clean
	@rm -rf $(OBJ_DIR)
	@echo "------------clean finish------------"

fclean: clean
	@rm -f $(LIBFT)
	@rm -f $(MINILIBX)
	@rm -f $(NAME)
	@echo "------------fclean finish------------"

re:
	@$(MAKE) fclean
	@$(MAKE) all
	@echo "------------fclean all finish------------"