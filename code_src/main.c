/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 11:26:06 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/05 16:49:03 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int     main(int ac, char **av)
{
    t_pixel *pixel;
    t_data *data;

	if (ac == 2)
	{
		if (!(data = (t_data *) malloc(sizeof(t_data))) || !(pixel = (t_pixel *) malloc(sizeof(t_pixel))))
		{
			perror("маллок не сработал)");
			exit(1);
		}
		data->head_pixel = pixel;
		read_file(av[1], data); // тут валидация
		write_list(av[1], pixel, data); // тут запись в листы
//		check_struct(pixel); // это просто посмотреть что записалось в листы

		//тут фришатся листы и я потом это вынесу
		free(data);
		t_pixel *tmp;
		while (pixel)
		{
			tmp = pixel->next;
			free(pixel);
			pixel = tmp;
		}
		// что бы чекать утечки
//		while (1)
//			continue;
	}
	else
	{
		return (write(1, "usage: fdf file_with_map\n", 25));
	}
}