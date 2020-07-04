/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   presets.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/04 14:03:41 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 14:03:41 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

// тут я считаю на сколько домножать координаты что бы изображение было ровно на половинку экрана
void				setting_scale(t_data *data)
{
	if (data->y_height > data->x_width)
	{
		if (IMG_SIZE / data->y_height != 3)
			data->scale = (int) (IMG_SIZE / 3.0 / data->y_height);
	}
	else
		if (IMG_SIZE / data->x_width != 3)
			data->scale = (int) (IMG_SIZE / 3.0 / data->x_width);
}

void				setting_center(t_data *data, t_fdf *fdf)
{
	t_pixel			*pixel;
	int 			image_center;
	unsigned int	img_center;
	unsigned int	fig_center;

	pixel = fdf->h_pixel;
	image_center = IMG_SIZE / 2;
	while (pixel)
	{
		pixel->x += image_center;
		pixel->y += image_center;
		pixel->z += image_center;
		pixel = pixel->next;
	}
	img_center = (IMG_SIZE * (IMG_SIZE / 4)) + (IMG_SIZE / 4);
	fig_center = (IMG_SIZE * ((data->y_height * data->scale) / 4)) +
			((data->x_width * data->scale) / 4);
	data->delta = img_center - fig_center;
}

void				move_centre_to_zero(t_pixel *pixel, t_data *data)
{
	unsigned int	half_x = data ->x_width / 2;
	unsigned int	half_y = data ->y_height / 2;
	int				half_z;

	half_z = data ->z_max / 2;
	while (pixel)
	{
		pixel->x -= (int) half_x;
		pixel->y -= (int) half_y;
		pixel->z -= half_z;
		pixel = pixel->next;
	}
}

