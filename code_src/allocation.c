/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/04 14:02:49 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 17:10:49 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int			allocation(t_fdf *fdf)
{
	t_data		*data;
	t_pixel		*pixel;
	t_pixel		*pixel_bak;

	if (!(data = (t_data *) malloc(sizeof(t_data))) ||
		(!(pixel = (t_pixel *) malloc(sizeof(t_pixel)))) ||
		(!(pixel_bak = (t_pixel *) malloc(sizeof(t_pixel)))))
	{
		free_error_exit("malloc error", 1, fdf);
		return (-1);
	}
	pixel->next = NULL;
	pixel_bak->next = NULL;
	fdf->h_data = data;
	fdf->h_pixel = pixel;
	fdf->pixel_bak = pixel_bak;
	data->h_pixel = pixel;
	printf("\n%p\n", fdf->pixel_bak);
	return (0);
}

// это создается новая нода листов ты пидор
t_pixel		*next(t_pixel *pixel)
{
	t_pixel		*tmp;

	tmp = (t_pixel*)malloc(sizeof(t_pixel));
	pixel->next = tmp;
	return (tmp);
}

void		backup_pixel(t_fdf *fdf, int mode)
{
	t_pixel		*source;
	t_pixel		*replica;

	source = fdf->h_pixel;
	replica = fdf->pixel_bak;
	if (mode == 0)
	{
		source = fdf->pixel_bak;
		replica = fdf->h_pixel;
	}
	if (source)
		while (source)
		{
			replica->x = source->x;
			replica->y = source->y;
			replica->z = source->z;
			replica->color = source->color;
			if (source->next && mode == 1)
				replica = next(replica);
			else if (source->next && mode == 0)
				replica = replica->next;
			else
				replica->next = NULL;
			source = source->next;
		}
	else
		free_error_exit("Проблема при создании бэкапа", 1, fdf);
}