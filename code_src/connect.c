/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   connect.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:07:26 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/11 13:31:36 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"
void scale(t_pixel *pixel)
{
	while (pixel)
	{
		pixel->x *= SCALE;
		pixel->y *= SCALE;
		pixel = pixel->next;
	}
}

void ft_connect(t_fdf *fdf, t_data *data) {

	fdf->mlx = mlx_init();
	fdf->win = mlx_new_window(fdf->mlx, WIN_SIZE, WIN_SIZE, data->file_name);
	scale(fdf->head_pixel);
	create_image(fdf, data->head_pixel, data);
	menu(fdf);
	mlx_hook(fdf->win, 2, 0, buttons_press, fdf);
	mlx_hook(fdf->win, 17, (1L << 17), close_window, fdf);

	mlx_loop(fdf->mlx);
}