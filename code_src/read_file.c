/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/04 14:04:07 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/10 10:23:38 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static void		find_maximum_z(char *str, t_data *data)
{
	int			num;

	num = ft_atoi(str);
	if (abs (num) > abs (data->z_max))
	{
		data->z_max = num;
	}
}

// тут проверяется цвет. если цвет валидный то устанавливается влаг в структурку data.color
// если хоть раз пришло не валидное значение цвета то устанавливается флаг -1 и цвет будет дефолтным
static void			z_checker(char *line, t_data *data, t_fdf *fdf)
{
    char		**nums;
    int			i;
    int			result_of_colour_validation;

    if (!(nums = ft_strsplit(line, ' '))) //free ok
	{
    	free_error_exit("Malloc error\n", 1, fdf); //allocated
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
			free(nums[i]);// allocated
        i++;
    }
	ft_free(nums); //allocated
}

void			read_file(char *file_name, t_data *data, t_fdf *fdf)
{
    char		*line;
    int			i;

	i = 0;
    data->fd = 0;
    line = NULL;
	data->file_name = file_name; //тут записываю название файла в стуктуру что бы потом использовать в графической части
    data->color = 0;// это флаг для цветов по умолчанию 0 значит цветов в карте нет
    data->z_max = 0; // максимальное значение по z - нужно будет для расчета скалирования
    data->y_max = (unsigned int) count_y_items(file_name);// тут записываю в структурку кол-во строк
    data->x_max = (unsigned int) count_x_items(file_name, fdf);// тут записываю в структурку количество точек в строке
	data->fd = open(file_name, O_RDONLY, 0);
    while (get_next_line(data->fd, &line)) //free ok
    {
        z_checker(line, data, fdf); // тут будет валидироваться значения по z (цифра и цвет)
		ft_free(line); //allocated
        i++;
    }
    close(data->fd);
    data->fd = 0;
}
