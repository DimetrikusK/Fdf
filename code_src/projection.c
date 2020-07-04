/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/11 10:49:55 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 10:59:22 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int				refresh(t_fdf *fdf, t_pixel *pixel)
{
	clear_image(fdf);
	create_image(fdf, pixel, fdf->h_data);
	return (0);
}

static void		swap(int *a, int *b)
{
	double		tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void			projection(t_fdf *fdf, int key)
{
	t_pixel		*pixel;

	pixel = fdf->h_pixel;
	if (key == ZOX && fdf->zox_is_active != 1)
	{
		fdf->zox_is_active = 1;
		fdf->zoy_is_active = 0;
		while (pixel)
		{
			swap(&(pixel->y), &(pixel->z));
			pixel = pixel->next;
		}
		refresh(fdf, fdf->h_pixel);
		pixel = fdf->h_pixel;
		while (pixel)
		{
			swap(&(pixel->z), &(pixel->y));
			pixel = pixel->next;
		}
	}
	else if (key == ZOY && fdf->zoy_is_active != 1)
	{
		fdf->zox_is_active = 0;
		fdf->zoy_is_active = 1;
		pixel = fdf->h_pixel;
		while (pixel)
		{
			swap(&(pixel->z), &(pixel->x));
			pixel = pixel->next;
		}
		refresh(fdf, fdf->h_pixel);
		pixel = fdf->h_pixel;
		while (pixel)
		{
			swap(&(pixel->z), &(pixel->x));
			pixel = pixel->next;
		}
	}
	else if (key == ISO)
	{
		int		dot_x;
		int		dot_y;
		int		dot_z;

		fdf->iso_is_active = 1;
		pixel = fdf->h_pixel;
		while (pixel)
		{
			dot_x = pixel->x;
			dot_y = pixel->y;
			dot_z = pixel->z;
			pixel->x = (int) ((dot_x - dot_y) * cos(0.523599));
			pixel->y = (int) (- dot_z + (dot_x + dot_y) * sin(0.523599));
			pixel = pixel->next;
		}
		setting_center(fdf->h_data, fdf);
		refresh(fdf, fdf->h_pixel);
		backup_pixel(fdf, 0);
	}
	else if (key == BACK)
	{
		fdf->zox_is_active = 0;
		fdf->zoy_is_active = 0;
		refresh(fdf, fdf->h_pixel);
	}
}