/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tear_down.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 19:45:27 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/03 10:00:40 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void 	free_pixel(t_pixel *pixel)
{
	t_pixel *tmp;

	tmp = NULL;
	while (pixel)
	{
		tmp = pixel->next;
		free(pixel);
		pixel = tmp;
	}
}

void		clear_image(t_fdf *fdf)
{
	printf("\n\nPING\n\n");
	ft_bzero((char *)fdf->data_ptr, (size_t) (IMG_SIZE * IMG_SIZE * (fdf->bit / 8)));
	printf("\n\nPING\n\n");

//	ft_bzero(fdf->data, fdf->pic->width * fdf->pic->height * (fdf->bits_per_pixel / 8));
}

void 	free_all(t_fdf *fdf)
{
	if (fdf->h_pixel)
		free_pixel(fdf->h_pixel);
	if (fdf->pixel_bak)
		free_pixel(fdf->pixel_bak);
	if (fdf->h_data)
		free(fdf->h_data);
	if (fdf)
		free(fdf);
}