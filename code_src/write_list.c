/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/04 14:04:36 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 17:48:00 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

// show what was written in lists of structures
//тут чисто для проверки печатать че там в листах
void		check_struct(t_pixel *pixel, t_data *data)
{
	while (pixel)
	{
		printf("pixel->x = %d \n", pixel->x);
		printf("pixel->y = %d \n", pixel->y);
		printf("pixel->z = %d \n", pixel->z);
		printf("data->y_height = %d \n", data->y_height);
		printf("data->x_width = %d \n", data->x_width);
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

// write coordinates into lists of structures
// если сюда дошло значить все валидное и здесь происходит запись в структуры листов
void		write_list(char *file_name, t_pixel *pixel, t_data *data, t_fdf *fdf)
{
	int		fd;
	char	*line;
	char	**numbers;
	char	**tmp;
	double	x;
	double	y;

	fd = open(file_name, O_RDONLY, 0);
	y = 0;
	while (get_next_line(fd, &line))
	{
		x = 0;
		if (!(numbers = ft_strsplit(line, ' '))) // сплитую значения в строке
		{
			free(line);
			free_error_exit("Malloc problem", 1, fdf);
		}
		tmp = numbers;
		while (*numbers)
		{
			pixel->x = (int) x++;
			pixel->y = (int) y;
			pixel->z = ft_atoi(*numbers);
			pixel->color = color(*numbers, data);
			pixel = (y == (data->y_height) -1 && \
				x == data->x_width) ? NULL : next(pixel); // если еще есть точки то создаю еще одну ноду со структурой
			numbers++;
		}
		ft_free_arr(tmp, data->x_width);
		free(line);
		y++;
	}
	close(fd);
}