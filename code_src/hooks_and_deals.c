/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_and_deals.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/09 18:13:10 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/10 22:38:59 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

int close_window(void *param)
{
	(void)param;
	exit(0);
	//тут бы наверно пофришить
}

int buttons_press(int key, void *param)
{
	if (key == ESC)
		close_window(param);
	return (0);
}