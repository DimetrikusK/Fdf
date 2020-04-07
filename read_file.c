#include "fdf.h"

int visota(char *file_name)
{
    char *line;
    int fd;
    int visota;

    fd = open(file_name, O_RDONLY, 0);
    visota = 0;
    while (get_next_line(fd, &line))
    {
       visota++;
       free(line);
    }
    close(fd);
    return (visota);
}

int    shirina(char *file_name)
{
    int shirina;
    int fd;
    char *line;

    fd = open(file_name, O_RDONLY, 0);
    get_next_line(fd, &line);
    shirina = ft_wdcounter(line, ' ');
    free(line);
    close(fd);
    return(shirina);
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

void    read_file(char *file_name, fdf *data)
{
    int fd;
    char *line;
    int i;

    data->visota = visota(file_name);
    data->shirina = shirina(file_name);
    data->chislo= (int **)malloc(sizeof(int*) * (data->visota + 1));
    i=0;
    while (i <= data->visota)
        data->chislo[i++] = (int*)malloc(sizeof(int) * (data->shirina + 1));
    fd = open(file_name, O_RDONLY, 0);
    i = 0;
    while (get_next_line(fd, &line))
    {
        file_matrix(data->chislo[i], line);
        free(line);
        i++;
    }
    close(fd);
    data->chislo[i] = NULL;

}