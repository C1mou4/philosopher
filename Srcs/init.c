/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmarie <mmarie@student.42perpignan.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/21 14:07:45 by chbouthe          #+#    #+#             */
/*   Updated: 2023/11/25 21:22:03 by mmarie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Include/philo.h"

void	init_mutex(t_data *data)
{
	int	i;

	pthread_mutex_init(&data->mutex_stop, NULL);
	pthread_mutex_init(&data->mutex_eat, NULL);
	pthread_mutex_init(&data->dead, NULL);
	pthread_mutex_init(&data->print, NULL);
	i = 0;
	while (i < data->philo_number)
	{
		pthread_mutex_init(&data->fork[i], NULL);
		data->philo[i].mutex_eat = &data->mutex_eat;
		data->philo[i].dead = &data->dead;
		i++;
	}
	i = 0;
	while (i < data->philo_number)
	{
		if (pthread_create(&data->philo[i].thread, NULL, \
				(void *)&philo_life, &data->philo[i]) != 0)
			return ;
		i++;
	}
}

int	make_philos(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->philo_number)
	{
		data->philo[i].p_id = i + 1;
		data->philo[i].last_eat = timestamp();
		data->philo[i].is_eating = 0;
		data->philo[i].infos = data;
		data->philo[i].meal_count = 0;
		if (i % 2 == 0)
		{
			data->philo[i].fork_l = i;
			data->philo[i].fork_r = (i + 1) % data->philo_number;
		}
		else
		{
			data->philo[i].fork_l = (i + 1) % data->philo_number;
			data->philo[i].fork_r = i;
		}
		i++;
	}
	init_mutex(data);
	ft_end(data);
	return (0);
}

void	make_data(int ac, char **argv, t_data *data)
{
	data->philo_number = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->philo = malloc(sizeof(t_philo) * data->philo_number);
	if (ac == 6)
		data->eats_number = ft_atoi(argv[5]);
	else
		data->eats_number = -1;
	data->fork = malloc(sizeof(pthread_mutex_t) * data->philo_number);
	data->time_begin = timestamp();
	data->dead_check = 0;
	if (!data->fork)
		set_err(3);
	printf(GREEN "make data OK. . .\n" RESET);
}

void	init_philo(int ac, char **av, t_data *data)
{
	data = malloc(sizeof(t_data));
	make_data(ac, av, data);
	make_philos(data);
}
