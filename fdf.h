#ifndef FDF_H
# define FDF_H

#include "libft/libft.h"

typedef struct s_pixel
{
    int 			x;
    int 			y;
    int				z;
    int     		color;
    struct s_pixel	*next;

}           		t_pixel;

typedef struct s_data
{
	int				x_width;
	int				y_height;
	int     		color;
	char 			*file_name;
}           		t_data;

void				read_file(char *file_name, t_data *data);
void 				write_list(char *file_name, t_pixel *pixel, t_data *data);
void				check_struct(t_pixel *pixel);
int					has_a_color(char *item);
int					color_is_valid(char *color);
int					ft_atoi_base(const char *str, int str_base);
int					color(char *item, t_data *data);



#endif