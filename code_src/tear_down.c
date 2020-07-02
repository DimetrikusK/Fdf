/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tear_down.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 19:45:27 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/05 19:58:36 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void 	free_list(t_pixel *pixel)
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
	ft_bzero(fdf->data_ptr, (size_t) (IMG_SIZE * IMG_SIZE *
									  (fdf->bit / 8)));
}