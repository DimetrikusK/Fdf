/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   presets.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/04 14:03:41 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/12 18:13:09 by jsabina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void				presets(t_fdf *fdf, int mode)
{
	if (mode == 4)
	{
		move_centre_to_zero(fdf->h_pixel, fdf->h_data);
		setting_scale(fdf->h_data);
		scale(fdf->h_pixel, fdf->h_data);
		setting_center(fdf->h_data, fdf);
	}
	else if (mode == 3)
	{
		move_centre_to_zero(fdf->h_pixel, fdf->h_data);
		setting_scale(fdf->h_data);
		scale(fdf->h_pixel, fdf->h_data);
	}
}

void				scale(t_pixel *pixel, t_data *data)
{
	while (pixel)
	{
		pixel->x *= data->scale;
		pixel->y *= data->scale;
		pixel->z *= data->scale;
		pixel = pixel->next;
	}
}

void				setting_scale(t_data *data)
{
	if (data->y_max > data->x_max)
	{
		if (IMG_SIZE / data->y_max != 2)
			data->scale = (int)(IMG_SIZE / 2.0 / data->y_max);
	}
	else
	{
		if (IMG_SIZE / data->x_max != 2)
			data->scale = (int)(IMG_SIZE / 2.0 / data->x_max);
	}
}

void				setting_center(t_data *data, t_fdf *fdf)
{
	t_pixel			*pixel;
	int				image_center;

	pixel = fdf->h_pixel;
	image_center = IMG_SIZE / 2;
	while (pixel)
	{
		pixel->x += image_center;
		pixel->y += image_center;
		pixel->z += image_center;
		pixel = pixel->next;
	}
	(void)data;
}

void				move_centre_to_zero(t_pixel *pixel, t_data *data)
{
	unsigned int	half_x;
	unsigned int	half_y;
	int				half_z;

	half_x = data->x_max / 2;
	half_y = data->y_max / 2;
	half_z = data->z_max / 2;
	while (pixel)
	{
		pixel->x -= (int)half_x;
		pixel->y -= (int)half_y;
		pixel->z -= half_z;
		pixel = pixel->next;
	}
}
