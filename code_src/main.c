/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 11:26:06 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/05 20:17:11 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int     main(int ac, char **av)
{
    t_pixel *pixel;
    t_data *data;

    pixel = NULL;
    data = NULL;
	if (ac == 2)
	{
		file_validation(av[1]);
		if (!(data = (t_data *) malloc(sizeof(t_data))) || !(pixel = (t_pixel *) malloc(sizeof(t_pixel))))
			free_error_exit("malloc error", 1, pixel, data);
		data->head_pixel = pixel;
		read_file(av[1], data); // тут валидация
		write_list(av[1], pixel, data); // тут запись в листы
		check_struct(pixel, data); // это просто посмотреть что записалось в листы

		free(data);
		free_list(pixel);
		// что бы чекать утечки
//		while (1)
//			continue;
	}
	else
	{
		return (write(1, "usage: fdf file_with_map\n", 25));
	}
}