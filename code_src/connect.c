/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   connect.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:07:26 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/03 08:27:59 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"
void scale(t_pixel *pixel, t_data *data)
{
	while (pixel)
	{
		pixel->x *= data->scale;
		pixel->y *= data->scale;
		pixel->z *= data->scale;
		pixel = pixel->next;
	}
	printf("finish scale\n");

}

void centre(t_pixel *pixel, t_data *data)
{
	while (pixel)
	{
//		pixel->x += data->delta;
//		pixel->y += data->delta;
//		pixel->z += data->delta;
//		printf("before\n");
//		printf("pixel->x = %f \n", pixel->x);
//		printf("pixel->y = %f \n", pixel->y);
//		printf("pixel->z = %f \n", pixel->z);
		pixel->x += data->delta;
		pixel->y += data->delta;
		pixel->z += data->delta;
//		printf("after\n");
//		printf("pixel->x = %f \n", pixel->x);
//		printf("pixel->y = %f \n", pixel->y);
//		printf("pixel->z = %f \n", pixel->z);
//		printf("pixel = %d \n", data->delta);
		pixel = pixel->next;

	}
	printf("finish centre\n");
}

void ft_connect(t_fdf *fdf, t_data *data) {

	fdf->mlx = mlx_init(); // инициализыция соодинения с графической библиотекой
	fdf->win = mlx_new_window(fdf->mlx, WIN_SIZE, WIN_SIZE, data->file_name); // соззается окно программы с заданными параметрами (ширина высота итд)
	printf("ping allocation");
	move_centre_to_zero(fdf->h_pixel, data); // для удобства вращений координаты фигуры перемещаются так, что бы ее центр оказался в начале координат(левый верхний угол)
	printf("\nping allocation2");
	setting_scale(data); // вычисляется на сколько можно увеличить координаты, что бы фигура была 1:3 к окну
	scale(fdf->h_pixel, data); // происходит перезаписывание листов с новыми координатами
	setting_center(data, fdf); // перемещение фигуры из угла в центр окна
//	centre(fdf->h_pixel, data);
	create_image(fdf, fdf->h_pixel, data);// создается имэдж(план подсвеченных пикселей)

	menu(fdf);

	mlx_hook(fdf->win, 2, 0, buttons_press, fdf); // в цикле слушаются нажатия клавиш
	mlx_hook(fdf->win, 17, (1L << 17), close_window, fdf); // слушается кнопка закрытия окна
	mlx_loop(fdf->mlx); // поддерживается соединение с графической библиотекой в бесконечном цикле
}