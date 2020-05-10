/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   text_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/10 16:09:32 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/10 16:09:32 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void menu(t_fdf *fdf)
{
    mlx_string_put(fdf->mlx, fdf->win, 10, 425, 0x00FFC0, "_________________________________________");
    mlx_string_put(fdf->mlx, fdf->win, 50, 450, 0x00FFC0, "Press ESC to exit");
}
