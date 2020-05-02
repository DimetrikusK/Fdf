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
    free(line);
    close(fd);
    return(x_width);
}

void    file_matrix(int *z_line, char *line)
{
    char **nums;
    int i;

    nums = ft_strsplit(line, ' ');
    i = 0;
    while (nums[i])
    {
        z_line[i]=ft_atoi(nums[i]);
        free(nums[i]);
        i++;
    }
    free(nums);
}

void    color (int x, int y, int x1, int y1, fdf *data)
{
    int z;
    int z1;

    z = data->z_matrix[(int)y][(int)x];
    z1 = data->z_matrix[(int)y1][(int)x1];
    data->color = (z) ? 0xfc0345 : 0xBBFAFF;
}

void    read_file(char *file_name, fdf *data)
{
    int fd;
    char *line;
    int i;

    data->y_height = y_height(file_name);
    data->x_width = x_width(file_name);
    data->z_matrix = (int **)malloc(sizeof(int*) * (data->y_height + 1));
    i=0;
    while (i <= data->y_height)
        data->z_matrix[i++] = (int*)malloc(sizeof(int) * (data->x_width + 1));
    fd = open(file_name, O_RDONLY, 0);
    i = 0;
    while (get_next_line(fd, &line))
    {
        file_matrix(data->z_matrix[i], line);
        free(line);
        i++;
    }
    close(fd);
    data->z_matrix[i] = NULL;

}