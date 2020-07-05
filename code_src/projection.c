/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/11 10:49:55 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/05 11:58:37 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void			projection(t_fdf *fdf, int key)
{
	t_pixel		*pixel;

	pixel = fdf->h_pixel;
	if (key == ZOX)
	{
		backup_pixel(fdf, 0);
		while (pixel)
		{
			ft_swap(&(pixel->y), &(pixel->z));
			pixel = pixel->next;
		}
		refresh(fdf, fdf->h_pixel);
	}
	else if (key == ZOY)
	{
		backup_pixel(fdf, 0);
		pixel = fdf->h_pixel;
		while (pixel)
		{
			ft_swap(&(pixel->z), &(pixel->x));
			pixel = pixel->next;
		}
		refresh(fdf, fdf->h_pixel);
	}
	else if (key == ISO)
	{
		int		dot_x;
		int		dot_y;
		int		dot_z;

		backup_pixel(fdf, 0);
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
	}
	else if (key == BACK)
	{
		backup_pixel(fdf, 0);
		refresh(fdf, fdf->h_pixel);
	}
}