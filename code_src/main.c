/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 11:26:06 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 16:11:05 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int			main(int ac, char **av)
{
	t_fdf	*fdf;

    fdf = NULL;
	if (ac == 2)
	{
		file_validation(av[1]);
		if (!(fdf = (t_fdf*)malloc(sizeof(t_fdf))) || allocation(fdf) != 0)
			free_error_exit("malloc error", 1, fdf);
		read_file(av[1], fdf->h_data, fdf); // тут валидация
//		write_list(av[1], fdf->h_pixel, fdf->h_data); // тут запись в листы
//		check_struct(fdf->h_pixel, fdf->h_data); // это просто посмотреть что записалось в листы
//		ft_connect(fdf, fdf->h_data);// тут начинается графическая магия
		free_all(fdf);
		free(fdf->h_data);
		free(fdf);
		// что бы чекать утечки
		while (1)
			continue;
	}
	else
		return (int) (write(1, "usage: fdf file_with_map\n", 25));
	return (0);
}