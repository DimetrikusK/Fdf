#include "../headers/fdf.h"

// тут я считаю на сколько домножать координаты что бы изображение было ровно на половинку экрана
void setting_scale(t_data *data)
{
	if (data->y_height > data->x_width)
	{
		if (IMG_SIZE / data->y_height != 3)
			data->scale = (int) (IMG_SIZE / 3.0 / data->y_height);
	}
	else
		if (IMG_SIZE / data->x_width != 3)
			data->scale = (int) (IMG_SIZE / 3.0 / data->x_width);
//	data->scale = 10;
	printf("scale = %d", data->scale);
}

void setting_center(t_data *data, t_fdf *fdf)
{
	t_pixel *pixel;
	pixel = fdf->h_pixel;
	int image_center = IMG_SIZE / 2;
	while (pixel)
	{
		pixel->x += image_center;
		pixel->y += image_center;
		pixel->z += image_center;
		printf("setting_center pixel->x = %d \n", pixel->x);
		printf("setting_center pixel->y = %d \n", pixel->y);
		printf("setting_center pixel->z = %d \n", pixel->z);
		pixel = pixel->next;
	}
	unsigned int img_center = (IMG_SIZE * (IMG_SIZE / 4)) + (IMG_SIZE / 4);
	unsigned int fig_center = (IMG_SIZE * ((data->y_height * data->scale) / 4)) + ((data->x_width * data->scale) / 4);
	unsigned int delta = img_center - fig_center;
	data->delta = delta;
//	int figure_center_x = (data->x_width - 1) / 2;
//	int figure_center_y = (data->y_height - 1) / 2;
//	data->figure_center_z = (data->z_max) / 2;
//	printf("\nx=%d\ny=%d\nz=%d\n", data->figure_center_x, data->figure_center_y, data->figure_center_z);
	printf("\nx=%d\ny=%d\nz=%d\n", img_center, fig_center, delta);
}

void move_centre_to_zero(t_pixel *pixel, t_data *data)
{
	unsigned int half_x = data ->x_width / 2;
	unsigned int half_y = data ->y_height / 2;
	int half_z = data ->z_max / 2;
	while (pixel)
	{
		pixel->x -= (int) half_x;
		pixel->y -= (int) half_y;
		pixel->z -= half_z;

		printf("move_centre_to_zero pixel->x = %d \n", pixel->x);
		printf("move_centre_to_zero pixel->y = %d \n", pixel->y);
		printf("move_centre_to_zero pixel->z = %d \n", pixel->z);
		pixel = pixel->next;
	}
	printf("finish scale\n");
}

