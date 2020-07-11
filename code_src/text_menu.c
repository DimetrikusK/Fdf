/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:09:32 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/07 10:46:43 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	menu(t_fdf *fdf)
{
    mlx_string_put(fdf->mlx, fdf->win, 20, 50, GREEN, " ESC exit");
    mlx_string_put(fdf->mlx, fdf->win, 20, 100, WHITE, " 1  ZOX projection");
    mlx_string_put(fdf->mlx, fdf->win, 20, 130, WHITE, " 2  ZOY projection");
    mlx_string_put(fdf->mlx, fdf->win, 20, 160, WHITE, " 3  ISO projection");
    mlx_string_put(fdf->mlx, fdf->win, 20, 190, WHITE,
    		" 0  PARALLEL projection");
    mlx_string_put(fdf->mlx, fdf->win, 20, 220, PINK,
            " SPACE   DISCO DISCO PARTIZANI");
}
