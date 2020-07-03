//
// Created by Rusakova Veronika on 02.07.2020.
//

#include "../headers/fdf.h"

int		allocation(t_fdf *fdf)
{
	t_data *data;
	t_pixel *pixel;
	t_pixel *pixel_bak;

	if (!(data = (t_data *) malloc(sizeof(t_data))) ||
		(!(pixel = (t_pixel *) malloc(sizeof(t_pixel)))) ||
		(!(pixel_bak = (t_pixel *) malloc(sizeof(t_pixel)))))
	{
		free_error_exit("malloc error", 1, fdf);
		return (-1);
	}
	fdf->h_data = data;
	fdf->h_pixel = pixel;
	fdf->pixel_bak = pixel_bak;
	data->h_pixel = pixel;
	return (0);
}

// это создается новая нода листов ты пидор
t_pixel *next(t_pixel *pixel)
{
	t_pixel *tmp;
	tmp = (t_pixel*)malloc(sizeof(t_pixel));
	pixel->next = tmp;
	return tmp;
}

void	backup_pixel(t_fdf *fdf)
{
	t_pixel *pixel;
	t_pixel *pixel_bak;

	pixel = fdf->h_pixel;
	pixel_bak = fdf->pixel_bak;

	if (pixel)
	{
		while (pixel)
		{
			pixel_bak->x = pixel->x;
			pixel_bak->y = pixel->y;
			pixel_bak->z = pixel->z;
			pixel_bak->color = pixel->color;
			if (pixel->next)
				pixel_bak = next(pixel_bak);
			else
				pixel_bak->next = NULL;
			pixel = pixel->next;
		}
	}
	else
		free_error_exit("Проблема при создании бэкапа", 1, fdf);
}