cmake_minimum_required(VERSION 3.15)
project(Fdf C)

set(CMAKE_C_STANDARD 11)

include_directories(test_map/)
include_directories(headers/)
include_directories(libft/)
include_directories(minilibx_macos/)

add_executable(a.out
        libft/ft_strchr.c
        libft/ft_strlen.c
        libft/ft_strsplit.c
        libft/ft_isdigit.c
        libft/ft_cnt_l.c
        libft/ft_free_arr.c
        libft/ft_memcpy.c
        libft/ft_memcmp.c
        libft/ft_memset.c
        libft/ft_strdup.c
        libft/libft.h
        libft/get_next_line.c
        libft/ft_cnt_w.c
        libft/ft_atoi.c
        libft/ft_memccpy.c
        libft/ft_strcmp.c
        libft/ft_memdel.c
        libft/ft_strcat.c
        libft/ft_strchr.c
        libft/ft_strrchr.c
        libft/ft_strclr.c
        libft/ft_strcpy.c
        libft/ft_strdel.c
        libft/ft_strjoin.c
        libft/ft_strlcat.c
        libft/ft_strncat.c
        libft/ft_strnew.c
        libft/ft_strnstr.c
        libft/ft_bzero.c
        code_src/text_menu.c
        libft/ft_strsub.c
        headers/fdf.h
#        minilibx_macos/Makefile
#        minilibx_macos/mlx.h
#        minilibx_macos/font.c
        minilibx_macos/mlx_init_loop.m
#        minilibx_macos/mlx_int.h
        minilibx_macos/mlx_int_str_to_wordtab.c
        minilibx_macos/mlx_new_image.m
#        minilibx_macos/mlx_new_window.h
        minilibx_macos/mlx_new_window.m
        minilibx_macos/mlx_shaders.c
        minilibx_macos/mlx_xpm.c
#        minilibx_macos/libmlx.a
        code_src/main.c
        libft/ft_atoi_base.c
        code_src/read_file.c
        code_src/write_list.c libft/ft_is_space.c libft/ft_is_hex.c code_src/file_validation.c code_src/errors.c code_src/tear_down.c code_src/connect.c code_src/image_creation.c code_src/hooks_and_deals.c code_src/draw_line.c code_src/projection.c libft/ft_swap.c code_src/presets.c code_src/allocation.c code_src/color.c code_src/counters.c)