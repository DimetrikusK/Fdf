//
// Created by Rusakova Veronika on 02.07.2020.
//

#include "../headers/fdf.h"

int		allocation(t_fdf *fdf)
{
	t_data *data;
	t_pixel *pixel;
	t_pixel *pixel_bak;

//	printf("ping allocation");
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