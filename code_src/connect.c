/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   connect.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:07:26 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/03 09:48:04 by dtaisha          ###   ########lyon.fr   */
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

	fdf->line = IMG_SIZE;
	fdf->bit = 32;
	fdf->endian = 0;
	fdf->img_ptr = mlx_new_image(fdf->mlx, IMG_SIZE, IMG_SIZE);
	fdf->data_ptr = (int *)mlx_get_data_addr(fdf->img_ptr, &fdf->bit, &fdf->line, &fdf->endian);

	move_centre_to_zero(fdf->h_pixel, data); // для удобства вращений координаты фигуры перемещаются так, что бы ее центр оказался в начале координат(левый верхний угол)
	setting_scale(data); // вычисляется на сколько можно увеличить координаты, что бы фигура была 1:3 к окну
	scale(fdf->h_pixel, data); // происходит перезаписывание листов с новыми координатами
	setting_center(data, fdf); // перемещение фигуры из угла в центр окна
	backup_pixel(fdf);
	check_struct(fdf->h_pixel, fdf->h_data); // это просто посмотреть что записалось в листы
	printf("\n\nРаздеееел\n\n");
	check_struct(fdf->pixel_bak, fdf->h_data); // это просто посмотреть что записалось в листы

//	centre(fdf->h_pixel, data);
	create_image(fdf, fdf->h_pixel, data);// создается имэдж(план подсвеченных пикселей)

	menu(fdf);

	mlx_hook(fdf->win, 2, 0, buttons_press, fdf); // в цикле слушаются нажатия клавиш
	mlx_hook(fdf->win, 17, (1L << 17), close_window, fdf); // слушается кнопка закрытия окна
	mlx_loop(fdf->mlx); // поддерживается соединение с графической библиотекой в бесконечном цикле
}