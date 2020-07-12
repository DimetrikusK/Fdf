/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   connect.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:07:26 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/12 17:29:11 by jsabina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void		ft_connect(t_fdf *fdf, t_data *data)
{
	fdf->mlx = mlx_init();
	fdf->win = mlx_new_window(fdf->mlx, WIN_X, WIN_Y, data->file_name);
	fdf->line = IMG_SIZE;
	fdf->bit = 32;
	fdf->endian = 0;
	fdf->img_ptr = mlx_new_image(fdf->mlx, IMG_SIZE, IMG_SIZE);
	fdf->data_ptr = (int *)mlx_get_data_addr
(fdf->img_ptr, &fdf->bit, &fdf->line, &fdf->endian);
	backup_pixel(fdf, 1);
	presets(fdf, 4);
	create_image(fdf, fdf->h_pixel, data);
	menu(fdf);
	mlx_hook(fdf->win, 2, 0, buttons_press, fdf);
	mlx_hook(fdf->win, 17, (1L << 17), close_window, fdf);
	mlx_loop(fdf->mlx);
}
