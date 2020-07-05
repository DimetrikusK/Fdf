/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_and_deals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:13:10 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/11 10:48:14 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int		close_window(t_fdf *fdf)
{
	free_all(fdf);
	exit(0);
}

int		buttons_press(int key, t_fdf *fdf)
{
	if (key == ESC)
		close_window(fdf);
	if (key == BACK || key == ZOX || key == ZOY || key == ISO)
		projection(fdf, key);
    if (key == COLOR)
        colorize(fdf);
	return (0);
}