/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/07/04 14:04:07 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/04 15:22:41 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "../headers/fdf.h"

static void		find_maximum_z(char *str, t_data *data)
{
	int			num;

	num = ft_atoi(str);
	if (abs (num) > abs (data->z_max))
	{
		data->z_max = num;
	}
}

// тут считаем строки
int				y_height(char *file_name)
{
    char *line;
    int fd;
    int y_height;

    y_height = 0;
	fd = open(file_name, O_RDONLY, 0);
    while (get_next_line(fd, &line))
    {
       y_height++;
       if (line)
       		free(line);
    }
    close(fd);
    return (y_height);
}

// тут считаем айтемы в строке и заодно проверяю на то что в каждой строке одинаковое кол-во точек
int				x_width(char *file_name, t_fdf *fdf)
{
    size_t		x_width;
    int			fd;
    char		*line;

    fd = open(file_name, O_RDONLY, 0);
	get_next_line(fd, &line);
	x_width = ft_cnt_w(line, ' ');
	free(line);
	while (get_next_line(fd, &line))
	{
		if (x_width != ft_cnt_w(line, ' '))
		{
			if (line)
				free(line);
			free_error_exit("Wrong number of elements in map", 1, fdf);
//			exit(1);
//			(void)fdf;
//			free_error_exit("Разное кол-во элеменов", 1, fdf);
		}
		if (line)
			free(line);
	}
    close(fd);
    return (int) (x_width);
}

// тут проверяется цвет. если цвет валидный то устанавливается влаг в структурку data.color
// если хоть раз пришло не валидное значение цвета то устанавливается флаг -1 и цвет будет дефолтным
void			z_checker(char *line, t_data *data)
{
    char		**nums;
    int			i;
    int			result_of_colour_validation;

    nums = ft_strsplit(line, ' ');
    i = 0;
    while (nums[i])
    {
    	result_of_colour_validation = has_a_color(nums[i]);
    	find_maximum_z(nums[i], data);
    	if (result_of_colour_validation == -1)
		{
    		perror("не валидный цвет");
    		data->color = -1;
		}
		else if (result_of_colour_validation == 1 && data->color != -1)
			data->color = 1;
		free(nums[i]);
        i++;
    }
    free(nums);
}

int				color_is_valid(char *color)
{
	int		number;

	number = (int) ft_strlen(color);
	if (number == 2 || number == 4 || number == 6)
		while (*color)
		{
			if (!(ft_is_hex((*color))))
				return (-1);
			color++;
		}
	else
		return (-1);
	return (1);
}

int				has_a_color(char *item)
{
	char		*color;

	if (!(color = ft_strchr(item, ',')))
		return (0);
	else
		if(++color && *color== '0' && *(color +1) == 'x')
		{
			if (color_is_valid(color +2) == 1)
			{
				return (1);
			}
		}
	return (-1);
}

void			read_file(char *file_name, t_data *data, t_fdf *fdf)
{
    int			fd;
    char		*line;
    int			i;

    fd = 0;
    line = NULL;
	data->file_name = file_name; //тут записываю название файла в стуктуру что бы потом использовать в графической части
    data->color = 0;// это флаг для цветов по умолчанию 0 значит цветов в карте нет
    data->z_max = 0; // максимальное значение по z - нужно будет для расчета скалирования
    data->y_height = (unsigned int) y_height(file_name);// тут записываю в структурку кол-во строк
    data->x_width = (unsigned int) x_width(file_name, fdf);// тут записываю в структурку количество точек в строке

    i = 0;
	fd = open(file_name, O_RDONLY, 0);
    while (get_next_line(fd, &line))
    {
        z_checker(line, data); // тут будет валидироваться значения по z (цифра и цвет)
        if (line)
        	free(line);
        i++;
    }
    close(fd);
}