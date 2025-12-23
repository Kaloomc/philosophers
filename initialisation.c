/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialisation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 18:04:06 by fgarnier          #+#    #+#             */
/*   Updated: 2025/12/23 15:12:28 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	init_fork(t_table *table)
{
	int	i;
	int	res;

	table->forks = malloc(sizeof(pthread_mutex_t) * (table->philo_num));
	if (!table->forks)
		return (0);
	i = 0;
	while (i < table->philo_num)
	{
		res = pthread_mutex_init(&table->forks[i], NULL);
		if (res)
		{
			clear_fork(table, i);
			return (0);
		}
		i++;
	}
	return (1);
}

int	init_philosopher(t_table *table)
{
	int	i;

	i = 0;
	table->philosophers = malloc(sizeof(t_philosopher) * table->philo_num);
	if (!table->philosophers)
		return (0);
	while (i < table->philo_num)
	{
		table->philosophers[i].ID = i + 1;
		table->philosophers[i].last_meal_time = get_time();
		table->philosophers[i].table = table;
		table->philosophers[i].left_fork = &table->forks[i];
		table->philosophers[i].right_fork = &table->forks[(i + 1)
			% table->philo_num];
		table->philosophers[i].meal_num = 0;
		pthread_mutex_init(&table->philosophers[i].meal_lock, NULL);
		i++;
	}
	return (1);
}

void	init_data(t_table *table, char **av)
{
	table->philo_num = ft_atoi(av[1]);
	table->time_to_die = ft_atoi(av[2]);
	table->time_to_eat = ft_atoi(av[3]);
	table->time_to_sleep = ft_atoi(av[4]);
	if (av[5])
		table->num_times_to_eat = ft_atoi(av[5]);
	else
		table->num_times_to_eat = -1;
	table->dead_flag = 0;
	pthread_mutex_init(&table->dead_lock, NULL);
	pthread_mutex_init(&table->write_lock, NULL);
}
