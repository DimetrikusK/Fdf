/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 11:42:27 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/09 09:54:22 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include "mlx.h"
# include <unistd.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include "libft.h"
# include <math.h>
# include <stdio.h>

# define WIN_X 1300
# define WIN_Y 900
# define IMG_SIZE 900

# define ESC 53
# define ZOX 18
# define ZOY 19
# define ISO 20
# define PARALLEL 29
# define COLOR 49

# define LEFT 123
# define RIGHT 124
# define UP 125
# define DOWN 126

# define GREEN 0x00FF00
# define PINK 0xFF1493
# define BLUE 0x4682B4
# define WHITE 0xFFFFFF

//это структурка для параметров пикселя
typedef struct		s_pixel
{
	int 			x;
	int 			y;
	int				z;
    int     		color;
    struct s_pixel	*next; // указатель на следующую такую же структурку
}           		t_pixel;

//это структурка со всякой нужной инфой которую в дальнейшем можно поюзать
// типо кол-ва строк столбцов. флаг цвета. имя карты
typedef struct		s_data
{
	unsigned int	x_max;
	unsigned int	y_max;
	int 			z_max;
	int     		color;
	t_pixel			*h_pixel;
	char 			*file_name;
	int				scale;
	int 			fd;
	unsigned int 	delta;
}           		t_data;

// для отрисовки линий. пришлось извернуться так как в функцию можно передавать только 4 аргумента
typedef struct 		s_near
{
	int				x1;
	int				y1;
	int				x2;
	int				y2;
	int				dx;
	int				dy;
	int				color;
} t_near;

// тут все что нужно для минилибы
typedef struct		s_fdf
{
	void			*mlx;
	void			*win;
	int           	*img_ptr;
	int            	*data_ptr;
	int				line;
	int				bit;
	int				endian;
	t_pixel			*h_pixel;
	t_pixel			*pixel_bak;
	t_data			*h_data;
	int 			color_flag;
}					t_fdf;

typedef struct 		s_draw_line_var
{
	int			error;
	int			signX;
	int			signY;
	int			coordinate;
	int 		error2;
}					t_draw_line_var;

void 				ft_connect(t_fdf *fdf, t_data *name);
void 				create_image(t_fdf *fdf, t_pixel *pixel, t_data *data);
int					refresh(t_fdf *fdf, t_pixel *pixel);
void 				menu(t_fdf *fdf);
void 				draw_line(t_fdf *fdf, t_pixel *pixel1, t_pixel *pixel2);
int 				close_window(t_fdf *fdf);
int					buttons_press(int key, t_fdf *fdf);
void				projection(t_fdf *fdf, int key);
void				clear_image(t_fdf *fdf);
void 				scale(t_pixel *pixel, t_data *data);
void				read_file(char *file_name, t_data *data, t_fdf *fdf);
void 				write_list(t_pixel *pixel, t_data *data, t_fdf *fdf, char *line);
void				check_struct(t_pixel *pixel, t_data *data);
int					has_a_color(char *item);
int					color_is_valid(char *color);
int					color(char *item, t_data *data);
void				error_exit(char *text, int code);
void				file_validation(char *filename);
void				free_error_exit(char *text, int code, t_fdf *fdf);
void 				free_pixel(t_pixel **pixel);
t_pixel 			*next(t_pixel *pixel);
void				setting_scale(t_data *data);
void				setting_center(t_data *data, t_fdf *fdf);
void				move_centre_to_zero(t_pixel *pixel, t_data *data);
int					allocation(t_fdf *fdf);
void				free_all(t_fdf *fdf);
void				backup_pixel(t_fdf *fdf, int mode);
void                colorize(t_fdf *fdf);
void				presets(t_fdf *fdf, int mode);
int					count_x_items(char *file_name, t_fdf *fdf);
int					count_y_items(char *file_name);
void				ft_free(void *item);
#endif