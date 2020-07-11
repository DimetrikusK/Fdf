/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/11 10:49:55 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/07 10:53:45 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"
static void 	zox(t_pixel *pixel)
{
	while (pixel)
	{
		ft_swap(&(pixel->y), &(pixel->z));
		pixel = pixel->next;
	}
}

static void 	zoy(t_pixel *pixel)
{
	while (pixel)
	{
		ft_swap(&(pixel->z), &(pixel->x));
		pixel = pixel->next;
	}
}

static void		iso(t_pixel *pixel)
{
	int		dot_x;
	int		dot_y;
	int		dot_z;

	while (pixel)
	{
		dot_x = pixel->x;
		dot_y = pixel->y;
		dot_z = pixel->z;
		pixel->x = (int) ((dot_x - dot_y) * cos(0.523599));
		pixel->y = (int) (- dot_z + (dot_x + dot_y) * sin(0.523599));
		pixel = pixel->next;
	}
}

void			projection(t_fdf *fdf, int key)
{
	t_pixel		*pixel;

	pixel = fdf->h_pixel;
	backup_pixel(fdf, 0);
	presets(fdf, 3);
	if (key == ZOX)
		zox(pixel);
	else if (key == ZOY)
		zoy(pixel);
	else if (key == ISO)
		iso(pixel);
	else if (key == PARALLEL)
	{
		backup_pixel(fdf, 0);
		presets(fdf, 3);
	}
	setting_center(fdf->h_data, fdf);
	refresh(fdf, fdf->h_pixel);
	check_struct(fdf->h_pixel, fdf->h_data);
}
