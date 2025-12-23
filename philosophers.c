/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 18:03:17 by fgarnier          #+#    #+#             */
/*   Updated: 2025/12/23 16:00:20 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	has_simulation_stopped(t_table *table)
{
	int	ret;

	pthread_mutex_lock(&table->dead_lock);
	ret = table->dead_flag;
	pthread_mutex_unlock(&table->dead_lock);
	return (ret);
}

void	set_simulation_stop(t_table *table, int state)
{
	pthread_mutex_lock(&table->dead_lock);
	table->dead_flag = state;
	pthread_mutex_unlock(&table->dead_lock);
}

void	start_simulation(t_table *table)
{
	int	i;

	i = 0;
	table->start_time = get_time();
	pthread_create(&table->reaper_id, NULL, &reaper_routine, table);
	while (i < table->philo_num)
	{
		pthread_create(&table->philosophers[i].thread_id, NULL,
			&philosopher_routine, &table->philosophers[i]);
		i++;
	}
}

void	update_thread(t_table *table)
{
	int	i;

	i = 0;
	pthread_join(table->reaper_id, NULL);
	while (i < table->philo_num)
		pthread_join(table->philosophers[i++].thread_id, NULL);
}

int	main(int ac, char **av)
{
	t_table	table;

	if (ac < 5 || ac > 6)
		return (1);
	init_data(&table, av);
	init_fork(&table);
	init_philosopher(&table);
	start_simulation(&table);
	update_thread(&table);
	clear_mutex(&table);
	return (0);
}
