cmake_minimum_required(VERSION 3.15)
project(Fdf C)

set(CMAKE_C_STANDARD 11)

include_directories(.)
include_directories(/libft)

add_executable(a.out
        libft/ft_atoi.c
        libft/ft_memccpy.c
        libft/ft_memdel.c
        libft/ft_strcat.c
        libft/ft_strchr.c
        libft/ft_strclr.c
        libft/ft_strcpy.c
        libft/ft_strdel.c
        libft/ft_strjoin.c
        libft/ft_strlcat.c
        libft/ft_strlen.c
        libft/ft_strncat.c
        libft/ft_strnew.c
        libft/ft_strnstr.c
        libft/ft_strsplit.c
        libft/ft_strsub.c
        libft/ft_wdcounter.c
        libft/get_next_line.c
        libft/libft.h
        fdf.h
        main.c
        ft_atoi_base.c
        read_file.c write_list.c)
