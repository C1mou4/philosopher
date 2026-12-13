/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmarie <mmarie@student.42perpignan.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/25 21:23:11 by mmarie            #+#    #+#             */
/*   Updated: 2023/11/25 23:14:56 by mmarie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Include/philo.h"

int	check_death2(t_philo *philo)
{
	affichage("is dead\n", philo);
	philo->infos->dead_check = 1;
	return (0);
}

int	check_death(t_philo *philo)
{
	int			dead;
	long long	timer;

	while (1)
	{
		pthread_mutex_lock(philo->dead);
		timer = timestamp() - philo->last_eat;
		if (timer > philo->infos->time_to_die)
			dead = 1;
		else
			dead = 0;
		pthread_mutex_unlock(philo->dead);
		if (dead)
		{
			check_death2(philo);
			return (0);
		}
		pthread_mutex_lock(philo->mutex_eat);
		if (philo->meal_count == philo->infos->eats_number)
		{
			pthread_mutex_unlock(philo->mutex_eat);
			return (0);
		}
		pthread_mutex_unlock(philo->mutex_eat);
	}
}

void	manger(t_philo *philo)
{
	pthread_mutex_lock(&(philo->infos->fork[philo->fork_l]));
	pthread_mutex_lock(&(philo->infos->fork[philo->fork_r]));
	affichage("has taken a fork\n", philo);
	affichage("has taken a fork\n", philo);
	philo->last_eat = timestamp();
	philo->meal_count++;
	affichage("is eating\n", philo);
	pthread_mutex_lock(philo->mutex_eat);
	usleep(philo->infos->time_to_eat * 1000);
	pthread_mutex_unlock(philo->mutex_eat);
	pthread_mutex_unlock(&(philo->infos->fork[philo->fork_l]));
	pthread_mutex_unlock(&(philo->infos->fork[philo->fork_r]));
}

void	ft_sleep(t_philo *philo)
{
	affichage("is sleeping\n", philo);
	usleep(philo->infos->time_to_sleep * 1000);
	return ;
}

void	*philo_life(t_philo *philo)
{
	pthread_t	death_th;

	pthread_create(&death_th, NULL, (void *)&check_death, philo);
	while (1)
	{
		if (philo->p_id % 2 == 0)
			usleep(2000);
		pthread_mutex_lock(philo->dead);
		if (philo->infos->dead_check != 0)
		{
			pthread_mutex_unlock(philo->dead);
			break ;
		}
		pthread_mutex_unlock(philo->dead);
		manger(philo);
		pthread_mutex_lock(philo->mutex_eat);
		if (philo->meal_count == philo->infos->eats_number)
		{
			pthread_mutex_unlock(philo->mutex_eat);
			break ;
		}
		pthread_mutex_unlock(philo->mutex_eat);
		ft_line_live(philo);
	}
	pthread_join(death_th, NULL);
}
