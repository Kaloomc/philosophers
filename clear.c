/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 18:16:10 by fgarnier          #+#    #+#             */
/*   Updated: 2025/12/23 15:59:51 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	clear_fork(t_table *table, int forks_num)
{
	int	i;

	i = 0;
	while (i < forks_num)
		pthread_mutex_destroy(&table->forks[i++]);
	free(table->forks);
}

void	clear_mutex(t_table *table)
{
	int	i;

	i = 0;
	clear_fork(table, table->philo_num);
	while (i < table->philo_num)
		pthread_mutex_destroy(&table->philosophers[i++].meal_lock);
	free(table->philosophers);
	pthread_mutex_destroy(&table->dead_lock);
	pthread_mutex_destroy(&table->write_lock);
}
