/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reaper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/23 14:21:21 by fgarnier          #+#    #+#             */
/*   Updated: 2025/12/23 16:13:34 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	reaper_check(t_philosopher *philo, long *tmp_last_meal,
		int *tmp_meals_count, int *philos_full)
{
	pthread_mutex_lock(&philo->meal_lock);
	*tmp_last_meal = philo->last_meal_time;
	*tmp_meals_count = philo->meal_num;
	pthread_mutex_unlock(&philo->meal_lock);
	if (get_time() - *tmp_last_meal > philo->table->time_to_die)
	{
		print_message("died", philo);
		set_simulation_stop(philo->table, 1);
		return (0);
	}
	if (philo->table->num_times_to_eat != -1
		&& *tmp_meals_count >= philo->table->num_times_to_eat)
		*philos_full += 1;
	return (1);
}

void	*reaper_routine(void *pointer)
{
	t_table	*table;
	int		i;
	long	tmp_last_meal;
	int		tmp_meals_count;
	int		philos_full;

	table = (t_table *)pointer;
	while (!has_simulation_stopped(table))
	{
		philos_full = 0;
		i = 0;
		while (i < table->philo_num)
		{
			if (!reaper_check(&table->philosophers[i++], &tmp_last_meal,
					&tmp_meals_count, &philos_full))
				return (NULL);
		}
		if (table->num_times_to_eat != -1 && philos_full == table->philo_num)
		{
			set_simulation_stop(table, 1);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
