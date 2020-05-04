#include "fdf.h"

int     main(int ac, char **av)
{
    t_pixel *pixel;
    t_data *data;

	if (ac == 2)
	{
		if (!(data = (t_data *) malloc(sizeof(t_data))) || !(pixel = (t_pixel *) malloc(sizeof(t_pixel))))
		{
			perror("маллок не сработал)");
			exit(1);
		}
		read_file(av[1], data); // тут валидация
		write_list(av[1], pixel, data); // тут запись в файл
		check_struct(pixel); // это просто посмотреть что записалось в листы

		free(data);
		// тут надо пофришить pixel
	}
	else
	{
		return (write(1, "usage: fdf file_with_map\n", 25));
	}
}