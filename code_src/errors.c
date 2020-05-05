/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 18:48:32 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/05 20:14:33 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

void	error_exit(char *text, int code)
{
	perror(text);
	exit(code);
}

void	free_error_exit(char *text, int code, t_pixel *pixel, t_data *data)
{
	if (pixel)
		free_list(pixel);
	if (data)
		free(data);
	perror(text);
	exit(code);
}