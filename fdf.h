#ifndef FDF_H
# define FDF_H

#include "libft/libft.h"

typedef struct
{
    int     x_width;
    int     y_height;
    int     **z_matrix;
    int     color;

}           fdf;

void    read_file(char *file_name, fdf *data);

#endif