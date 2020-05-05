/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 11:42:27 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/05 20:02:28 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

#include "../libft/libft.h"

//это структурка для параметров пикселя
typedef struct s_pixel
{
    int 			x;
    int 			y;
    int				z;
    int     		color;
    struct s_pixel	*next; // указатель на следующую такую же структурку

}           		t_pixel;

//это структурка со всякой нужной инфой которую в дальнейшем можно поюзать
// типо кол-ва строк столбцов. флаг цвета. имя карты
typedef struct s_data
{
	int				x_width;
	int				y_height;
	int     		color;
	t_pixel			*head_pixel;
	char 			*file_name;
}           		t_data;

void				read_file(char *file_name, t_data *data);
void 				write_list(char *file_name, t_pixel *pixel, t_data *data);
void				check_struct(t_pixel *pixel, t_data *data);
int					has_a_color(char *item);
int					color_is_valid(char *color);
int					color(char *item, t_data *data);
void				error_exit(char *text, int code);
void				file_validation(char *filename);
void				free_error_exit(char *text, int code, t_pixel *pixel, t_data *data);
void 				free_list(t_pixel *pixel);


#endif