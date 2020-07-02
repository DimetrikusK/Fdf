/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/11 10:49:55 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/02 21:40:27 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int				refresh(t_fdf *fdf, t_pixel *pixel)
{
	clear_image(fdf);
	create_image(fdf, pixel, fdf->head_of_data);
	mlx_put_image_to_window(fdf->mlx, fdf->win, fdf->img_ptr, 0, 0);
	return (0);
}

static void swap(int *a, int *b)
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
		refresh(fdf, fdf->head_pixel);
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
		refresh(fdf, fdf->head_pixel);
		pixel = fdf->head_pixel;
		while (pixel)
		{
			swap(&(pixel->z), &(pixel->x));
			pixel = pixel->next;
		}
	}
	else if (key == ISO)
	{
		fdf->iso_is_active = 1;
		pixel = fdf->head_pixel;
//		pixel_tmp = NULL;
//		int i = 0;
		int dot_x;
		int dot_y;
		int dot_z;
		while (pixel)
		{
			dot_x = pixel->x;
			dot_y = pixel->y;
			dot_z = pixel->z;
			printf("x back ISO %d\n", dot_x);
			printf("y back ISO %d\n", dot_y);
			printf("z back ISO %d\n\n", dot_z);

//			*x = (previous_x - previous_y) * cos(0.523599);
//			*y = -z + (previous_x + previous_y) * sin(0.523599);

			pixel->x = (int) ((dot_x - dot_y) * cos(0.523599));
			pixel->y = (int) (- dot_z + (dot_x + dot_y) * sin(0.523599));
			printf("x after ISO %f\n", cos(0.523599));
			printf("x after ISO %d\n", pixel->x);
			printf("y after ISO %d\n", pixel->y);
			printf("z after ISO %d\n\n", pixel->z);
			printf("dx %d\n", dot_x - dot_y);
//			pixel_tmp->next = pixel->next;
			pixel = pixel->next;
//			pixel_tmp = pixel_tmp->next;
//			if(pixel != NULL)
//				pixel_tmp = next(pixel_tmp);
		}
//		printf("OK");
//		check_struct(pixel, fdf->head_of_data);
		refresh(fdf, fdf->head_pixel);
//		free_list(pixel_tmp_head);
	}

	else if (key == BACK)
	{
		fdf->zox_is_active = 0;
		fdf->zoy_is_active = 0;
		refresh(fdf, fdf->head_pixel);
	}
}

