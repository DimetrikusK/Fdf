/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:09:32 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/11 13:22:13 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void menu(t_fdf *fdf)
{
    mlx_string_put(fdf->mlx, fdf->win, 10, WIN_SIZE - 100, 0x00FFC0, "_________________________________________");
    mlx_string_put(fdf->mlx, fdf->win, 30, WIN_SIZE -80, 0x00FFC0, "Press ESC to exit");
    mlx_string_put(fdf->mlx, fdf->win, 30, WIN_SIZE -60, 0x00FFC0, "Press 1 to ZOY projection");
    mlx_string_put(fdf->mlx, fdf->win, 30, WIN_SIZE -40, 0x00FFC0, "Press 2 to ZOX projection");
    mlx_string_put(fdf->mlx, fdf->win, 30, WIN_SIZE -20, 0x00FFC0, "Press 0 to XOY projection");
}
