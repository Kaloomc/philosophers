/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 23:58:37 by fgarnier          #+#    #+#             */
/*   Updated: 2025/12/23 14:20:01 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	eat(t_philosopher *philo)
{
	print_message("is eating", philo);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_time = get_time();
	philo->meal_num += 1;
	pthread_mutex_unlock(&philo->meal_lock);
	ft_usleep(philo->table->time_to_eat, philo->table);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	take_forks(t_philosopher *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_message("has taken a fork", philo);
	if (philo->table->philo_num == 1)
	{
		ft_usleep(philo->table->time_to_die, philo->table);
		pthread_mutex_unlock(philo->left_fork);
		return ;
	}
	pthread_mutex_lock(philo->right_fork);
	print_message("has taken a fork", philo);
}

void	*philosopher_routine(void *pointer)
{
	t_philosopher	*philo;

	philo = (t_philosopher *)pointer;
	if (philo->ID % 2 == 0)
		ft_usleep(1, philo->table);
	while (!has_simulation_stopped(philo->table))
	{
		take_forks(philo);
		if (philo->table->philo_num == 1)
			return (NULL);
		eat(philo);
		print_message("is sleeping", philo);
		ft_usleep(philo->table->time_to_sleep, philo->table);
		print_message("is thinking", philo);
	}
	return (NULL);
}
