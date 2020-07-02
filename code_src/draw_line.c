/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:15:14 by dtaisha           #+#    #+#             */
/*   Updated: 2020/06/12 00:07:12 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

static void  draw_pixels(t_fdf *fdf, t_near *near, t_data *data)
{
	int error;
	int signX;
	int signY;
	int coordinate;

	near->dx = abs(near->x2 - near->x1);
	near->dy = abs(near->y2 - near->y1);
	printf("near->dx = %d \n", near->dx);
	printf("near->dy = %d \n", near->dy);

	signX = near->x1 < near->x2 ? 1 : -1;
	signY = near->y1 < near->y2 ? 1 : -1;
	error = near->dx - near->dy;
	coordinate = near->x2 + ((near->y2) * IMG_SIZE);
//	coordinate = abs(near->x2) + (abs(near->y2) * IMG_SIZE);
//	printf("delta %d %d \n", data->delta, fdf->bit);
	printf("coordinate %d\n", coordinate);
	(void)data;
//	printf("setting_center pixel->y = %f \n", near->y2);
	if ((near->x2 >= 0) && (near->y2 >= 0) && (near->x2 <= IMG_SIZE) && (near->y2 <= IMG_SIZE))
	{
		fdf->data_ptr[coordinate] = (char)near->color;
		printf("valid coordinate %d\n", coordinate);

	}
	while((near->x1 != near->x2) || (near->y1 != near->y2))
	{
		coordinate = near->x1 + (near->y1 * IMG_SIZE);
//		coordinate = abs(near->x1) + (abs(near->y1) * IMG_SIZE);
		if ((near->x1 >= 0) && (near->y2 >= 0) && (near->x2 <= IMG_SIZE) && (near->y2 <= IMG_SIZE))
		{
			fdf->data_ptr[coordinate] = (char) near->color;
			printf("valid coordinate cycle %d\n", coordinate);

		}
		printf("coordinate cycle %d\n", coordinate);
		(void)fdf;
		const int error2 = error * 2;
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

void draw_line(t_fdf *fdf, t_pixel *pixel1, t_pixel *pixel2, t_data *data)
{
	t_near *near;

	near = (t_near *) malloc(sizeof(t_near));
	near->color = pixel1->color;
	near->x1 = (int)pixel1->x;
	near->x2 = (int)pixel2->x;
	near->y1 = (int)pixel1->y;
	near->y2 = (int)pixel2->y;
	printf("send to draw near->x1 = %d \n", near->x1);
	printf("send to draw near->y1 = %d \n", near->y1);
	printf("send to draw near->x2 = %d \n", near->x2);
	printf("send to draw near->y2 = %d \n", near->y2);
	draw_pixels(fdf, near, data);
	free(near);
}