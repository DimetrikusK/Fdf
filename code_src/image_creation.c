/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image_creation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:11:15 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/10 21:04:55 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void ft_create_image(t_fdf *fdf, t_pixel *pixel, t_data *data)
{
	t_pixel *pixel_next_line;
	fdf->line = IMG_SIZE;
	fdf->bit = 4;
	fdf->endian = 0;
	fdf->img_ptr = mlx_new_image(fdf->mlx, IMG_SIZE, IMG_SIZE);

	fdf->data_ptr = (double *)mlx_get_data_addr(fdf->img_ptr, &fdf->bit, &fdf->line, &fdf->endian);

	//тут я задаю отступы для пикселей
	while (pixel)
	{
		pixel->x *= SCALE;
		pixel->y *= SCALE;
//		fdf->data_ptr[(pixel->x) + (pixel->y) * IMG_SIZE] = pixel->color;
		pixel = pixel->next;
	}

	//прорисовка горизонтальных линий
	pixel = data->head_pixel;
	while (pixel->next)
	{
		if (pixel->x != (data->x_width -1 ) * SCALE)
			draw_line(fdf, pixel, pixel->next);
		pixel = pixel->next;
	}

	//прорисовка вертикальных линий
	pixel = data->head_pixel;
	pixel_next_line = data->head_pixel;
	while (pixel_next_line->y == 0)
		pixel_next_line= pixel_next_line->next;
	while (pixel_next_line)
	{
		draw_line(fdf, pixel, pixel_next_line);
		pixel = pixel->next;
		pixel_next_line = pixel_next_line->next;
	}
	mlx_put_image_to_window(fdf->mlx, fdf->win, fdf->img_ptr, 50, 50);
}