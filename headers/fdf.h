/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 11:42:27 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/10 22:52:55 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

#include "../minilibx_macos/mlx.h"
#include <unistd.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
#include "../libft/libft.h"
# include <math.h>
#include <stdio.h>

# define WIN_SIZE 1000
# define IMG_SIZE 500
# define SCALE 10

# define ESC 53


//это структурка для параметров пикселя
typedef struct s_pixel
{
    double 			x;
	double 			y;
	double			z;
    int     		color;
    struct s_pixel	*next; // указатель на следующую такую же структурку

}           		t_pixel;

//это структурка со всякой нужной инфой которую в дальнейшем можно поюзать
// типо кол-ва строк столбцов. флаг цвета. имя карты
typedef struct s_data
{
	unsigned int	x_width;
	unsigned int	y_height;
	int     		color;
	t_pixel			*head_pixel;
	char 			*file_name;
}           		t_data;

// для отрисовки линий. пришлось извернуться так как в функцию можно передавать только 4 аргумента
typedef struct 			s_near
{
	double				x1;
	double				y1;
	double				x2;
	double				y2;
	double				dx;
	double				dy;
	int					color;
} t_near;

// тут все что нужно для минилибы
typedef struct			s_fdf
{
	void				*mlx;
	void				*win;
	char            	*img_ptr;
	double            	*data_ptr;
	int                 line;
	int                 bit;
	int                 endian;


//	double				scale;
//	struct s_near	*near_px;
//    void				*img;
}						t_fdf;


void ft_connect(t_fdf *fdf, t_data *name);
void ft_create_image(t_fdf *fdf, t_pixel *pixel, t_data *data);

void menu(t_fdf *fdf);
void draw_line(t_fdf *fdf, t_pixel *pixel1, t_pixel *pixel2);

int close_window(void *param);
int buttons_press(int key, void *param);


void				read_file(char *file_name, t_data *data);
void 				write_list(char *file_name, t_pixel *pixel, t_data *data);
void				check_struct(t_pixel *pixel, t_data *data);
int					has_a_color(char *item);
int					color_is_valid(char *color);
int					color(char *item, t_data *data);
void				error_exit(char *text, int code);
void				file_validation(char *filename);
void				free_error_exit(char *text, int code, t_pixel *pixel, t_data *data, t_fdf *fdf);
void 				free_list(t_pixel *pixel);


#endif