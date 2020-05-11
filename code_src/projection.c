/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/11 10:49:55 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/11 14:11:35 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int				refresh(t_fdf *fdf)
{
	clear_image(fdf);
	create_image(fdf, fdf->head_pixel, fdf->head_of_data);
	mlx_put_image_to_window(fdf->mlx, fdf->win, fdf->img_ptr, 50, 50);
	return (0);
}

static void swap(double *a, double *b)
{
	double tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	projection(t_fdf *fdf, int key)
{
	t_pixel *pixel;
	pixel = fdf->head_pixel;
	if (key == ZOX && fdf->zox_is_active != 1)
	{
		fdf->zox_is_active = 1;
		fdf->zoy_is_active = 0;
		while (pixel)
		{
			swap(&(pixel->y), &(pixel->z));
			pixel = pixel->next;
		}
		refresh(fdf);
		pixel = fdf->head_pixel;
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
		pixel = fdf->head_pixel;
		while (pixel)
		{
			swap(&(pixel->z), &(pixel->x));
			pixel = pixel->next;
		}
		refresh(fdf);
		pixel = fdf->head_pixel;
		while (pixel)
		{
			swap(&(pixel->z), &(pixel->x));
			pixel = pixel->next;
		}
	}
	else if (key == BACK)
	{
		fdf->zox_is_active = 0;
		fdf->zoy_is_active = 0;
		refresh(fdf);
	}
}

