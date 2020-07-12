/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 11:26:06 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/12 17:15:39 by jsabina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int			main(int ac, char **av)
{
	t_fdf	*fdf;

	fdf = NULL;
	if (ac == 2)
	{
		file_validation(av[1]);
		if (!(fdf = (t_fdf*)malloc(sizeof(t_fdf))) || allocation(fdf) != 0)
			free_error_exit("Malloc error\n", 1, fdf);
		read_file(av[1], fdf->h_data, fdf);
		write_list(fdf->h_pixel, fdf->h_data, fdf, NULL);
		ft_connect(fdf, fdf->h_data);
		free_all(fdf);
	}
	else
		return (int)(write(1, "usage: ./fdf [file_with_map]\n", 29));
	return (0);
}
