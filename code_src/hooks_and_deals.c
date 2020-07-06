/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_and_deals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:13:10 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/06 09:10:33 by dtaisha          ###   ########lyon.fr   */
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
	else if (key == BACK || key == ZOX || key == ZOY || key == ISO)
		projection(fdf, key);
	else if (key == COLOR)
        colorize(fdf);
	return (0);
}