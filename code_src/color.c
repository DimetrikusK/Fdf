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
