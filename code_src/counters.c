/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   counters.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/08 08:33:22 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/09 09:36:56 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"


// тут считаем строки
int				count_y_items(char *file_name)
{
	char *line;
	int fd;
	int y_max;

	y_max = 0;
	fd = open(file_name, O_RDONLY, 0);
	while (get_next_line(fd, &line))
	{
		y_max++;
		ft_free(line); //allocated
	}
	close(fd);
	return (y_max);
}

// тут считаем айтемы в строке и заодно проверяю на то что в каждой строке одинаковое кол-во точек
int				count_x_items(char *file_name, t_fdf *fdf)
{
	size_t		x_max;
	int			fd;
	char		*line;

	fd = open(file_name, O_RDONLY, 0);
	get_next_line(fd, &line); //free ok
	x_max = ft_cnt_w(line, ' ');
	ft_free(line); //allocated
	while (get_next_line(fd, &line))
	{
		if (x_max != ft_cnt_w(line, ' '))
			free_error_exit("Wrong number of elements in map\n", 1, fdf);
		ft_free(line); //allocated
	}
	close(fd);
	return (int) (x_max);
}
