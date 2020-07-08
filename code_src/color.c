//
// Created by Dread Taisha on 7/5/20.
//

#include "fdf.h"

void        colorize(t_fdf *fdf)
{
    t_pixel     *pixel;

	pixel = fdf->h_pixel;
    if (fdf->color_flag >= 0 && fdf->color_flag <= 2)
    	fdf->color_flag += 1;
	else
		fdf->color_flag = 0;
    while (pixel)
	{
    	if (fdf->color_flag == 1)
			pixel->color = GREEN;
		else if (fdf->color_flag == 2)
			pixel->color = PINK;
		else if (fdf->color_flag == 3)
			pixel->color = BLUE;
		else if (fdf->color_flag == 0)
			pixel->color = WHITE;
		pixel = pixel->next;
	}
	refresh(fdf, fdf->h_pixel);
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
