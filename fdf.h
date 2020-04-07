#ifndef FDF_H
# define FDF_H

#include "libft/libft.h"

typedef struct
{
    int     shirina;
    int     visota;
    int     **chislo;

}           fdf;

void    read_file(char *file_name, fdf *data);

#endif