//
// Created by Rusakova Veronika on 04.05.2020.
//

#include "../headers/fdf.h"

t_pixel *next(t_pixel *pixel)
{
	t_pixel *tmp;
	tmp = (t_pixel*)malloc(sizeof(t_pixel));
	pixel->next = tmp;
	return tmp;
}

// show what was written in lists of structures
void check_struct(t_pixel *pixel)
{
	while (pixel)
	{
		printf("pixel->x = %d \n", pixel->x);
		printf("pixel->y = %d \n", pixel->y);
		printf("pixel->z = %d \n", pixel->z);
		printf("pixel->color = %d \n\n", pixel->color);
		pixel = pixel->next;
	}
}

int		color(char *item, t_data *data)
{
	if (data->color == 1)
		if ((item = ft_strchr(item, 'x')))
			return (ft_atoi_base(++item, 16));
	return (0xFFFFFF);
}

// write coordinates into lists of structures
void write_list(char *file_name, t_pixel *pixel, t_data *data)
{
	int fd;
	char *line;
	char **numbers;
	char **tmp;
	int x;
	int y;

	fd = open(file_name, O_RDONLY, 0);
	y = 0;
	while (get_next_line(fd, &line))
	{
		x = 0;
		numbers = ft_strsplit(line, ' ');
		tmp = numbers;
		while (*numbers)
		{
			pixel->x = x++;
			pixel->y = y;
			pixel->z = ft_atoi(*numbers);
			pixel->color = color(*numbers, data);
			pixel = (y == (data->y_height) -1 && x == data->x_width) ? NULL : next(pixel);
			numbers++;
		}
		ft_free_arr(tmp, 19);
		free(line);
		y++;
	}
	close(fd);
}