/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmarie <mmarie@student.42perpignan.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 17:23:41 by chbouthe          #+#    #+#             */
/*   Updated: 2023/11/25 23:14:28 by mmarie           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# define PHILO_MAX 300

/* 		COLORS 		*/
# define BACK "\e[0;30m"
# define ROUGE "\e[0;31m"
# define GREEN "\e[0;32m"
# define YELLOW "\e[0;33m"
# define BLUE "\e[0;34m"
# define WHT "\e[0;37m"
# define RESET "\e[0m"

# include <stdio.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_philo
{
	int						p_id;
	long long				last_eat;
	int						is_eating;
	int						meal_count;
	int						fork_r;
	int						fork_l;
	pthread_mutex_t			*mutex_eat;
	pthread_mutex_t			*dead;
	pthread_t				thread;
	struct s_data			*infos;
}							t_philo;

typedef struct s_data
{
	int						philo_number;
	int						eats_number;
	int						time_to_die;
	int						time_to_eat;
	int						time_to_sleep;
	int						dead_check;
	long long				time_begin;
	pthread_mutex_t			*fork;
	pthread_mutex_t			mutex_stop;
	pthread_mutex_t			mutex_eat;
	pthread_mutex_t			print;
	pthread_mutex_t			dead;
	pthread_t				thread;
	t_philo					*philo;
}							t_data;

void			ft_putchar_fd(char c, int fd);
void			ft_putnbr_fd(long long n, int fd);
void			ft_sleep(t_philo *philo);
long long		timestamp(void);
void			ft_putstr_fd(char *s, int fd);
void			*philo_life(t_philo *philo);
void			ft_usleep(int ms);
void			ft_end(t_data *data);
int				verif_num(char **av);
void			set_err(int err_type);
void			init_philo(int ac, char **av, t_data *data);
void			make_data(int ac, char **argv, t_data *data);
int				ft_atoi(const char *str);
int				check_params(char **av);
void			affichage(char *str, t_philo *philo);
void			ft_line_live(t_philo *philo);
void			thinks(t_philo *philo);

#endif
