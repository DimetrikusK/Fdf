/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   connect.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:07:26 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/10 22:08:19 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void ft_connect(t_fdf *fdf, t_data *data) {

	fdf->mlx = mlx_init();
	fdf->win = mlx_new_window(fdf->mlx, WIN_SIZE, WIN_SIZE, data->file_name);
	ft_create_image(fdf, data->head_pixel, data);
	menu(fdf);
	mlx_hook(fdf->win, 2, 0, buttons_press, (void *)0);
	mlx_hook(fdf->win, 17, (1L << 17), close_window, (void *)0);

	mlx_loop(fdf->mlx);
}