/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_and_deals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:13:10 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/09 09:07:18 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int		close_window(t_fdf *fdf)
{
	free_all(fdf); //allocated
	exit(0);
}

static void			move(t_fdf *fdf, int key)
{
	int			dx;
	int			dy;
	t_pixel		*pixel;

	dx = 0;
	dy = 0;
	pixel = fdf->h_pixel;
	if (key == LEFT)
		dx = -10;
	else if (key == RIGHT)
		dx = 10;
	else if (key == UP)
		dy = 10;
	else if (key == DOWN)
		dy = -10;
	while (pixel)
	{
		pixel->x += dx;
		pixel->y += dy;
		pixel = pixel->next;
	}
	refresh(fdf, fdf->h_pixel);
}

int		buttons_press(int key, t_fdf *fdf)
{
	if (key == ESC)
		close_window(fdf);
	else if (key == PARALLEL || key == ZOX || key == ZOY || key == ISO)
		projection(fdf, key);
	else if (key == COLOR)
        colorize(fdf);
	else if (key == LEFT || key == RIGHT || key == UP || key == DOWN)
		move(fdf, key);
	return (0);
}
