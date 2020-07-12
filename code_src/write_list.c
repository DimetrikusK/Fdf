/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsabina <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/12 18:35:46 by jsabina           #+#    #+#             */
/*   Updated: 2020/07/12 18:35:51 by jsabina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int			color(char *item, t_data *data)
{
	if (data->color == 1)
		if ((item = ft_strchr(item, 'x')))
			return (ft_atoi_base(++item, 16));
	return (0xFFFFFF);
}

static void	pixel_coord(double x, double y, t_pixel *pixel, char *numbers)
{
	pixel->x = (int)x;
	pixel->y = (int)y;
	pixel->z = ft_atoi(numbers);
}

void		write_list(t_pixel *pi, t_data *data, t_fdf *fdf, char *line)
{
	char	**numbers;
	char	**tmp;
	double	x;
	double	y;

	data->fd = open(data->file_name, O_RDONLY, 0);
	y = 0;
	while (get_next_line(data->fd, &line))
	{
		x = 0;
		if (!(numbers = ft_strsplit(line, ' ')))
			free_error_exit("Malloc problem\n", 1, fdf);
		tmp = numbers;
		while (*numbers)
		{
			pixel_coord(x++, y, pi, *numbers);
			pi->color = color(*numbers, data);
			pi = (y == (data->y_max) - 1 && x == data->x_max) ? NULL : next(pi);
			numbers++;
		}
		ft_free_arr(tmp, data->x_max);
		ft_free(line);
		y++;
	}
	close(data->fd);
}
