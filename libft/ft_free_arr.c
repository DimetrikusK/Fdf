/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_arr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtaisha <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2019/09/21 15:57:23 by dtaisha           #+#    #+#             */
/*   Updated: 2020/05/05 16:25:38 by dtaisha          ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_free_arr(char **str, size_t n)
{
	while (n)
	{
		free(str[n]);
		n--;
	}
	ft_strdel(str);
	if (str)
		free(str);
	return (NULL);
}
