/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image_creation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:11:15 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/11 12:26:45 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"
static void horizont_lines(t_fdf *fdf, t_data *data, t_pixel *pixel)
{
	unsigned int	i;

	i = 1;

	while (pixel->next)
	{
		if (i <= (data->x_width -1))
			draw_line(fdf, pixel, pixel->next);
		else
			i = 0;
		pixel = pixel->next;
		i++;
	}
}

static void vertical_lines(t_fdf *fdf, t_data *data, t_pixel *pixel)
{
	unsigned int	i;
	t_pixel *pixel_next_line;

	i = 1;
	pixel_next_line = data->head_pixel;
	while (i++ <= (data->x_width))
		pixel_next_line = pixel_next_line->next;
	while (pixel_next_line)
	{
		draw_line(fdf, pixel, pixel_next_line);
		pixel = pixel->next;
		pixel_next_line = pixel_next_line->next;
	}
}

void create_image(t_fdf *fdf, t_pixel *pixel, t_data *data)
{
//	unsigned int i;
//	i = 1;
//	t_pixel *pixel_next_line;
	fdf->line = IMG_SIZE;
	fdf->bit = 4;
	fdf->endian = 0;
	fdf->img_ptr = mlx_new_image(fdf->mlx, IMG_SIZE, IMG_SIZE);

	fdf->data_ptr = (double *)mlx_get_data_addr(fdf->img_ptr, &fdf->bit, &fdf->line, &fdf->endian);

//	//тут я задаю отступы для пикселей
//	while (pixel)
//	{
//		pixel->x *= SCALE;
//		pixel->y *= SCALE;
////		fdf->data_ptr[(pixel->x) + (pixel->y) * IMG_SIZE] = pixel->color;
//		pixel = pixel->next;
//	}
	//прорисовка горизонтальных и вертикальных линий
	horizont_lines(fdf, data, pixel);
	vertical_lines(fdf, data, pixel);

	mlx_put_image_to_window(fdf->mlx, fdf->win, fdf->img_ptr, 50, 50);
}