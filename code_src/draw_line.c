/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:15:14 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/09 10:43:37 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static t_draw_line_var * draw_line_presets(t_near *near, t_fdf *fdf)
{
	t_draw_line_var		*var;

	if (!(var = (t_draw_line_var*)malloc(sizeof(t_draw_line_var)))) //free ok
	{
		ft_free(var);//allocated
		ft_free(near);//allocated
		free_error_exit("Malloc error\n", 1, fdf);
	}
	near->dx = abs(near->x2 - near->x1);
	near->dy = abs(near->y2 - near->y1);
	var->signX = near->x1 < near->x2 ? 1 : -1;
	var->signY = near->y1 < near->y2 ? 1 : -1;
	var->error = near->dx - near->dy;
	var->coordinate = near->x2 + ((near->y2) * IMG_SIZE);
	return (var);
}

static void		draw_pixels(t_fdf *fdf, t_near *near)
{
	t_draw_line_var *var;

	var = draw_line_presets(near, fdf);
	if ((near->x2 >= 0) && (near->y2 >= 0) && (near->x2 <= IMG_SIZE)
											&& (near->y2 <= IMG_SIZE))
		fdf->data_ptr[var->coordinate] = near->color;
	while((near->x1 != near->x2) || (near->y1 != near->y2))
	{
		var->coordinate = near->x1 + (near->y1 * IMG_SIZE);
		if ((near->x1 >= 0) && (near->y2 >= 0) && (near->x2 <= IMG_SIZE)
												&& (near->y2 <= IMG_SIZE))
			fdf->data_ptr[var->coordinate] = near->color;
		var->error2 = var->error * 2;
		if(var->error2 > -near->dy)
		{
			var->error -= near->dy;
			near->x1 += var->signX;
		}
		if(var->error2 < near->dx)
		{
			var->error += near->dx;
			near->y1 += var->signY;
		}
	}
	ft_free(var);
}

void			draw_line(t_fdf *fdf, t_pixel *pixel1, t_pixel *pixel2)
{
	t_near		*near;

	if (!(near = (t_near *) malloc(sizeof(t_near)))) //free ok
	{
		ft_free(near);//allocated
		free_error_exit("Malloc error\n", 1, fdf);
	}
	near->color = pixel1->color;
	near->x1 = pixel1->x;
	near->x2 = pixel2->x;
	near->y1 = pixel1->y;
	near->y2 = pixel2->y;
	draw_pixels(fdf, near);
	ft_free(near);//allocated
}