/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:15:14 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/09 07:42:15 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

// cut lines
static void		draw_pixels(t_fdf *fdf, t_near *near)
{
	int			error;
	int			signX;
	int			signY;
	int			coordinate;
	int 		error2;

	near->dx = abs(near->x2 - near->x1);
	near->dy = abs(near->y2 - near->y1);
	signX = near->x1 < near->x2 ? 1 : -1;
	signY = near->y1 < near->y2 ? 1 : -1;
	error = near->dx - near->dy;
	coordinate = near->x2 + ((near->y2) * IMG_SIZE);
	if ((near->x2 >= 0) && (near->y2 >= 0) && (near->x2 <= IMG_SIZE) && (near->y2 <= IMG_SIZE))
		fdf->data_ptr[coordinate] = near->color;
	while((near->x1 != near->x2) || (near->y1 != near->y2))
	{
		coordinate = near->x1 + (near->y1 * IMG_SIZE);
		if ((near->x1 >= 0) && (near->y2 >= 0) && (near->x2 <= IMG_SIZE) && (near->y2 <= IMG_SIZE))
			fdf->data_ptr[coordinate] = near->color;
		error2 = error * 2;
		if(error2 > -near->dy)
		{
			error -= near->dy;
			near->x1 += signX;
		}
		if(error2 < near->dx)
		{
			error += near->dx;
			near->y1 += signY;
		}
	}
}

void			draw_line(t_fdf *fdf, t_pixel *pixel1, t_pixel *pixel2)
{
	t_near		*near;

	if (!(near = (t_near *) malloc(sizeof(t_near)))) //free ok
	{
		ft_free(near);//allocated
		free_error_exit("Malloc error\n", 1, fdf);
	}
	near->color = pixel1->color;
	near->x1 = pixel1->x;
	near->x2 = pixel2->x;
	near->y1 = pixel1->y;
	near->y2 = pixel2->y;
	draw_pixels(fdf, near);
	ft_free(near);//allocated
}