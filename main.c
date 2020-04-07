#include "fdf.h"

//int     deal_key(int key, void *data)
//{
//    printf("%d", key);
//    return(0);
//}

int     main(int argc, char **argv)
{
    fdf *data;

    data = (fdf*)malloc(sizeof(fdf));
    read_file(argv[1], data);

    int i;
    int j;

    i = 0;
    while (i < data->visota)
    {
        j = 0;
        while (j < data->shirina)
        {
            printf("%3d", data->chislo[i][j]);
            j++;
        }
        printf("\n");
        i++;
    }

}