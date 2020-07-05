/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/11 10:49:55 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/05 21:05:34 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"
static void 	zox(t_fdf *fdf, t_pixel *pixel)
{
	backup_pixel(fdf, 0);
	while (pixel)
	{
		ft_swap(&(pixel->y), &(pixel->z));
		pixel = pixel->next;
	}
	refresh(fdf, fdf->h_pixel);
}

static void 	zoy(t_fdf *fdf, t_pixel *pixel)
{
	backup_pixel(fdf, 0);
	while (pixel)
	{
		ft_swap(&(pixel->z), &(pixel->x));
		pixel = pixel->next;
	}
	refresh(fdf, fdf->h_pixel);
}

static void		iso(t_fdf *fdf, t_pixel *pixel)
{
	int		dot_x;
	int		dot_y;
	int		dot_z;

	backup_pixel(fdf, 0);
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
}

void			projection(t_fdf *fdf, int key)
{
	t_pixel		*pixel;

	pixel = fdf->h_pixel;
	if (key == ZOX)
		zox(fdf, pixel);
	else if (key == ZOY)
		zoy(fdf, pixel);
	else if (key == ISO)
		iso(fdf, pixel);
	else if (key == BACK)
	{
		backup_pixel(fdf, 0);
		refresh(fdf, fdf->h_pixel);
	}
}