/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:09:32 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 10:20:02 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void	menu(t_fdf *fdf)
{
    mlx_string_put(fdf->mlx, fdf->win, 20, 50, 0xFF12, " ESC  exit");
    mlx_string_put(fdf->mlx, fdf->win, 20, 100, 0xFF12, " 1   ZOY projection");
    mlx_string_put(fdf->mlx, fdf->win, 20, 130, 0xFF12, " 2   ZOX projection");
    mlx_string_put(fdf->mlx, fdf->win, 20, 160, 0xFF12, " 3   ISO projection");
    mlx_string_put(fdf->mlx, fdf->win, 20, 200, 0xFF12, " 0   XOY projection");
}
