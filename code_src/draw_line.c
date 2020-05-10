/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:15:14 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/10 21:30:34 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

static void  draw_pixels(t_fdf *fdf, t_near *near)
{
	double error;
	double signX;
	double signY;

	near->dx = fabs(near->x2 - near->x1);
	near->dy = fabs(near->y2 - near->y1);
	signX = near->x1 < near->x2 ? 1 : -1;
	signY = near->y1 < near->y2 ? 1 : -1;
	error = near->dx - near->dy;
	fdf->data_ptr[(int)((near->x2) + (near->y2) * IMG_SIZE)] = near->color;
	while(near->x1 != near->x2 || near->y1 != near->y2)
	{
		fdf->data_ptr[(int)((near->x1) + (near->y1) * IMG_SIZE)] = near->color;
		const double error2 = error * 2;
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

void draw_line(t_fdf *fdf, t_pixel *pixel1, t_pixel *pixel2)
{
	t_near *near;

	near = (t_near *) malloc(sizeof(t_near));
	near->color = pixel1->color;
	near->x1 = pixel1->x;
	near->x2 = pixel2->x;
	near->y1 = pixel1->y;
	near->y2 = pixel2->y;
	draw_pixels(fdf, near);
	free(near);
}