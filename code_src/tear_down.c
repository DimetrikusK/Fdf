/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tear_down.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 19:45:27 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/08 10:56:33 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void			free_pixel(t_pixel **pixel)
{
	t_pixel		*tmp;
	t_pixel		*pixel_ptr;

	pixel_ptr = *pixel;
	while (pixel_ptr)
	{
		tmp = pixel_ptr->next;
		free(pixel_ptr);
		pixel_ptr = tmp;
	}
	*pixel = NULL;
}


void			clear_image(t_fdf *fdf)
{
	ft_bzero((char *)fdf->data_ptr, (size_t) (IMG_SIZE * IMG_SIZE * (fdf->bit / 8)));
}

void 			free_all(t_fdf *fdf)
{
	t_data *data;

	data = fdf->h_data;
	if (data->line)
		free(data->line);
	if (fdf->h_pixel)
		free_pixel(&fdf->h_pixel);
	if (fdf->pixel_bak)
		free_pixel(&fdf->pixel_bak);
	if (fdf->h_data)
		free(fdf->h_data);
	if (fdf)
		free(fdf);
}

void			ft_free(void *item)
{
	if (item)
		free(item);
}