/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jsabina <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/12 18:34:54 by jsabina           #+#    #+#             */
/*   Updated: 2020/07/12 18:35:05 by jsabina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static void		find_maximum_z(char *str, t_data *data)
{
	int			num;

	num = ft_atoi(str);
	if (abs(num) > abs(data->z_max))
	{
		data->z_max = num;
	}
}

static void		z_checker(char *line, t_data *data, t_fdf *fdf)
{
	char		**nums;
	int			i;
	int			result_of_colour_validation;

	if (!(nums = ft_strsplit(line, ' ')))
	{
		free_error_exit("Malloc error\n", 1, fdf);
	}
	i = 0;
	while (nums[i])
	{
		result_of_colour_validation = has_a_color(nums[i]);
		find_maximum_z(nums[i], data);
		if (result_of_colour_validation == -1)
		{
			ft_putstr("Invalid color\n");
			data->color = -1;
		}
		else if (result_of_colour_validation == 1 && data->color != -1)
			data->color = 1;
		if (nums[i])
			free(nums[i]);
		i++;
	}
	ft_free(nums);
}

void			read_file(char *file_name, t_data *data, t_fdf *fdf)
{
	char		*line;
	int			i;

	i = 0;
	data->fd = 0;
	line = NULL;
	data->file_name = file_name;
	data->color = 0;
	data->z_max = 0;
	data->y_max = (unsigned int)count_y_items(file_name);
	data->x_max = (unsigned int)count_x_items(file_name, fdf);
	data->fd = open(file_name, O_RDONLY, 0);
	while (get_next_line(data->fd, &line))
	{
		z_checker(line, data, fdf);
		ft_free(line);
		i++;
	}
	close(data->fd);
	data->fd = 0;
}
