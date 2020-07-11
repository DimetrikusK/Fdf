/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <dtaisha@student.21-school.ru>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2020/05/05 18:43:50 by dtaisha           #+#    #+#             */
/*   Updated: 2020/07/09 07:42:15 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static int		check_end(char *name)
{
	char		*end;

	end = NULL;
	if ((end = ft_strrchr(name, '.')))
		if (!(ft_strcmp(end, ".fdf")))
			return (1);
	return (0);
}

//todo модифицировать в функцию открывающую файл и возвращающую fd шник
static int		check_open(char *filename)
{
	int			fd;

	fd = 0;
	if (!(fd = open(filename, O_RDONLY, 0)))
		return (-1);
	close(fd);
	return (1);
}

static int		check_emptynes(char *filename)
{
	int			fd;
	char		*line;

	fd = 0;
	line = NULL;
	fd = open(filename, O_RDONLY, 0);
	get_next_line(fd, &line); //free ok
	if (line == NULL)
	{
		close(fd);
		return (0);
	}
	ft_free(line); //allocated
	while (get_next_line(fd, &line)) // free ok
		ft_free(line); //allocated
	close(fd);
	return (1);
}

void			file_validation(char *filename)
{
	if (!check_end(filename))
		error_exit("Error: format of file is not correct\n", 1);
	if (!check_open(filename))
		error_exit("Error: something wrong with fd\n", 1);
	if (!check_emptynes(filename))
		error_exit("Error: file is empty or does not exist\n", 1);
}


