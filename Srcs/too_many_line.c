/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   too_many_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmarie <mmarie@student.42perpignan.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/25 21:37:15 by mmarie            #+#    #+#             */
/*   Updated: 2023/11/25 23:15:07 by mmarie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Include/philo.h"

void	ft_line_live(t_philo *philo)
{
	ft_sleep(philo);
	thinks(philo);
}

long long	timestamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	ft_end(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_number)
	{
		if (pthread_join(data->philo[i].thread, NULL) != 0)
			return ;
		i++;
	}
	i = 0;
	free(data->fork);
	free(data->philo);
	free(data);
}

void	affichage(char *str, t_philo *philo)
{
	pthread_mutex_lock(philo->dead);
	if (philo->infos->dead_check == 0)
	{
		ft_putnbr_fd(timestamp() - philo->infos->time_begin, 1);
		ft_putchar_fd(' ', 1);
		ft_putnbr_fd(philo->p_id, 1);
		ft_putchar_fd(' ', 1);
		ft_putstr_fd(str, 1);
	}
	pthread_mutex_unlock(philo->dead);
}

void	thinks(t_philo *philo)
{
	affichage("is thinking\n", philo);
}
