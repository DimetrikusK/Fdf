/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/04 14:04:36 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/09 09:49:48 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

// show what was written in lists of structures
//тут чисто для проверки печатать че там в листах
void		check_struct(t_pixel *pixel, t_data *data)
{
	while (pixel)
	{
		printf("pixel->x = %d \n", pixel->x);
		printf("pixel->y = %d \n", pixel->y);
		printf("pixel->z = %d \n", pixel->z);
		printf("data->y_max = %d \n", data->y_max);
		printf("data->x_max = %d \n", data->x_max);
		printf("pixel->z = %d \n", pixel->z);
		printf("pixel->color = %d \n\n", pixel->color);
		pixel = pixel->next;
	}
	printf("прочитано");
}

// тут я проверяю флаг цвета и если с цветом все было ок то перевожу его в инт
// иначе впиливаю дефолтный белый
int			color(char *item, t_data *data)
{
	if (data->color == 1)
		if ((item = ft_strchr(item, 'x')))
			return (ft_atoi_base(++item, 16));
	return (0xFFFFFF);
}

static void pixel_coord(double x, double y, t_pixel *pixel, char *numbers)
{
	pixel->x = (int) x;
	pixel->y = (int) y;
	pixel->z = ft_atoi(numbers);

}
// write coordinates into lists of structures
// если сюда дошло значить все валидное и здесь происходит запись в структуры листов
void		write_list(t_pixel *pixel, t_data *data, t_fdf *fdf, char *line)
{
	char	**numbers;
	char	**tmp;
	double	x;
	double	y;

	data->fd = open(data->file_name, O_RDONLY, 0);
	y = 0;
	while (get_next_line(data->fd, &line)) // free ok
	{
		x = 0;
		if (!(numbers = ft_strsplit(line, ' '))) // сплитую значения в строке
			free_error_exit("Malloc problem\n", 1, fdf); //allocated
		tmp = numbers;
		while (*numbers)
		{
			pixel_coord(x++, y, pixel, *numbers);
			pixel->color = color(*numbers, data);
			pixel = (y == (data->y_max) -1 && x == data->x_max) ? NULL : next(pixel); // если еще есть точки то создаю еще одну ноду со структурой
			numbers++;
		}
		ft_free_arr(tmp, data->x_max); //allocated
		ft_free(line); // allocated
		y++;
	}
	close(data->fd);
}
