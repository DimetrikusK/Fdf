/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image_creation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:11:15 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/03 09:48:04 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"
static void horizont_lines(t_fdf *fdf, t_data *data, t_pixel *pixel)
{
	unsigned int	i;
//	printf("start %f", pixel->x);
	i = 1;
//	int tmp_i = 0;
	while (pixel)
	{
//		printf("%d", tmp_i++);
		if (i <= (data->x_width -1))
			draw_line(fdf, pixel, pixel->next, data);
		else
			i = 0;
		pixel = pixel->next;
		i++;
	}
	printf("\nhorizont ok\n");
}

static void vertical_lines(t_fdf *fdf, t_data *data, t_pixel *pixel)
{
	unsigned int	i;
	t_pixel *pixel_next_line;

	i = 1;
	pixel_next_line = data->h_pixel;
	while (i++ <= (data->x_width))
		pixel_next_line = pixel_next_line->next;
	while (pixel_next_line)
	{
		printf("send to draw\n");
		printf("setting_center pixel->x = %d \n", pixel->x);
		printf("setting_center pixel->y = %d \n", pixel->y);
		printf("setting_center pixel->z = %d \n", pixel->z);
		draw_line(fdf, pixel, pixel_next_line, data);
		pixel = pixel->next;
		pixel_next_line = pixel_next_line->next;
	}
}

void create_image(t_fdf *fdf, t_pixel *pixel, t_data *data)
{

//	fdf->line = IMG_SIZE;
//	fdf->bit = 4;
//	fdf->endian = 0;
//	fdf->img_ptr = mlx_new_image(fdf->mlx, IMG_SIZE, IMG_SIZE);
//	fdf->data_ptr = (int *)mlx_get_data_addr(fdf->img_ptr, &fdf->bit, &fdf->line, &fdf->endian);
	//прорисовка горизонтальных и вертикальных линий
	printf("fgsdg!!!!!!!!");
	horizont_lines(fdf, data, pixel);
	printf("\nhorizont_finish\n");
	vertical_lines(fdf, data, pixel);
	printf("\nvertical_finish\n");

	mlx_put_image_to_window(fdf->mlx, fdf->win, fdf->img_ptr, 0, 0);
}