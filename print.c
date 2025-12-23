/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/23 15:52:55 by fgarnier          #+#    #+#             */
/*   Updated: 2025/12/23 16:15:15 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <string.h>

void	print_color_prefix(int id)
{
	int	r;
	int	g;
	int	b;

	r = (id * 133 + 50) % 200 + 55;
	g = (id * 233 + 20) % 200 + 55;
	b = (id * 77 + 90) % 200 + 55;
	printf("\033[38;2;%d;%d;%dm", r, g, b);
}

static char	*get_emoji(char *str)
{
	if (strcmp(str, "has taken a fork") == 0)
		return (E_FORK);
	if (strcmp(str, "is eating") == 0)
		return (E_EAT);
	if (strcmp(str, "is sleeping") == 0)
		return (E_SLEEP);
	if (strcmp(str, "is thinking") == 0)
		return (E_THINK);
	if (strcmp(str, "died") == 0)
		return (E_DIE);
	return ("");
}

void	print_message(char *str, t_philosopher *philo)
{
	size_t	time;
	char	*emoji;

	pthread_mutex_lock(&philo->table->write_lock);
	time = get_time() - philo->table->start_time;
	if (!has_simulation_stopped(philo->table) || strcmp(str, "died") == 0)
	{
		emoji = get_emoji(str);
		if (strcmp(str, "died") == 0)
		{
			printf("\033[1;4;31m[%zums] Philosopher %d %s %s\033[0m\n", time,
				philo->ID, str, emoji);
		}
		else
		{
			print_color_prefix(philo->ID);
			printf("[%zums] Philosopher %d %s %s", time, philo->ID, str, emoji);
			printf("\033[0m\n");
		}
	}
	pthread_mutex_unlock(&philo->table->write_lock);
}
