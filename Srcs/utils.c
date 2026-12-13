/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmarie <mmarie@student.42perpignan.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/17 11:22:59 by chbouthe          #+#    #+#             */
/*   Updated: 2023/11/25 21:51:03 by mmarie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Include/philo.h"

void	set_err(int err_type)
{
	if (err_type == 1)
		printf(YELLOW "Args == nbr\n" RESET);
	else if (err_type == 2)
		printf(YELLOW "(folder : init.c || data->philo)\n" RESET);
	else if (err_type == 3)
		printf(YELLOW "make_data||memory allocation fail \n" RESET);
	else if (err_type == 4)
		printf(YELLOW "\n" RESET);
	else if (err_type == 5)
		printf(YELLOW "\n" RESET);
	exit(0);
}

int	verif_num(char **av)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	while (av[i])
	{
		while (av[i][j])
		{
			if (av[i][j] >= '0' && av[i][j] <= '9')
				j++;
			else
				return (1);
			if (j > 9)
				return (1);
		}
		j = 0;
		i++;
	}
	return (0);
}
