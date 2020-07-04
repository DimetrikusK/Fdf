/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tear_down.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 19:45:27 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 16:11:05 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void			free_pixel(t_pixel *pixel)
{
	t_pixel		*tmp;

	tmp = NULL;
	while (pixel)
	{
		tmp = pixel->next;
		free(pixel);
		pixel = tmp;
	}
}

//
//void			free_pixel(t_pixel **pixel)
//{
//	t_pixel		*tmp;
//	t_pixel		*tmp2;
//
//	tmp2 = *pixel;
//	while (tmp2)
//	{
//		write(1, "2", 1);
//		tmp = tmp2->next;
//		free(tmp2);
//		tmp2 = tmp;
//	}
//	*pixel = NULL;
//	printf("PING");
//}
//

void			clear_image(t_fdf *fdf)
{
	ft_bzero((char *)fdf->data_ptr, (size_t) (IMG_SIZE * IMG_SIZE * (fdf->bit / 8)));
}

void 			free_all(t_fdf *fdf)
{
	if (fdf->h_pixel)
		free_pixel(fdf->h_pixel);
	if (fdf->pixel_bak)
		free_pixel(fdf->pixel_bak);
//	if (fdf->h_data)
//		free(fdf->h_data);
//	if (fdf)
//		free(fdf);
}