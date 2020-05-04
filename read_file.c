#include "fdf.h"


int y_height(char *file_name)
{
    char *line;
    int fd;
    int y_height;

    fd = open(file_name, O_RDONLY, 0);
    y_height = 0;
    while (get_next_line(fd, &line))
    {
       y_height++;
       free(line);
    }
    close(fd);
    return (y_height);
}

int    x_width(char *file_name)
{
    int x_width;
    int fd;
    char *line;

    fd = open(file_name, O_RDONLY, 0);
	get_next_line(fd, &line);
	x_width = ft_wdcounter(line, ' ');
	while (get_next_line(fd, &line))
	{
		if (x_width != ft_wdcounter(line, ' '))
		{
			perror("Разное кол-во элеменов");
			exit(1);
		}
	}
    free(line);
    close(fd);
    return(x_width);
}

void    z_checker(char *line, t_data *data)
{
    char **nums;
    int i;
    int	result_of_colour_validation;

    nums = ft_strsplit(line, ' ');
    i = 0;
    while (nums[i])
    {
    	result_of_colour_validation = has_a_color(nums[i]);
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

int		ft_isdigit(int c)
{
	if (c <= '9' && c >= '0')
		return (1);
	else
		return (0);
}

int ft_is_a_hex(char c)
{
	return (ft_isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'));
}

/*
модель RGB
p { color: #F00} #rgb
p { color: #FF0000 }  #rrggbb
 */

int		color_is_valid(char *color)
{
	int number;
	number = ft_strlen(color);
	if (number == 2 || number == 4 || number == 6)
		while (*color)
		{
			if (!(ft_is_a_hex((*color))))
				return (-1);
			color++;
		}
	else
		return (-1);
	return (1);
}

int		has_a_color(char *item)
{
	char *color;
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

void		read_file(char *file_name, t_data *data)
{
    int fd;
    char *line;
    int i;

    data->file_name = file_name;
    data->color = 0;
    data->y_height = y_height(file_name);
    data->x_width = x_width(file_name);

    fd = open(file_name, O_RDONLY, 0);
    i = 0;
    while (get_next_line(fd, &line))
    {
        z_checker(line, data);
        free(line);
        i++;
    }
    close(fd);
}