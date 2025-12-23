/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/22 17:46:54 by fgarnier          #+#    #+#             */
/*   Updated: 2025/12/23 15:53:20 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define E_FORK "🍴"
# define E_EAT "🍝"
# define E_SLEEP "💤"
# define E_THINK "🤔"
# define E_DIE "💀"

typedef struct s_table	t_table;

typedef struct s_philosopher
{
	int					ID;
	size_t				meal_num;
	size_t				last_meal_time;
	t_table				*table;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	pthread_t			thread_id;
	pthread_mutex_t		meal_lock;
}						t_philosopher;

typedef struct s_table
{
	pthread_t			reaper_id;
	int					philo_num;
	size_t				time_to_die;
	size_t				time_to_eat;
	size_t				time_to_sleep;
	int					num_times_to_eat;
	size_t				start_time;
	int					dead_flag;
	pthread_mutex_t		*forks;
	pthread_mutex_t		write_lock;
	pthread_mutex_t		dead_lock;
	t_philosopher		*philosophers;
}						t_table;

// philosopher
int						has_simulation_stopped(t_table *table);
void					set_simulation_stop(t_table *table, int state);

// reaper
void					*reaper_routine(void *pointer);

// utils
unsigned long			get_time(void);
void					ft_usleep(long time_in_ms, t_table *table);
int						ft_atoi(const char *str);
void					print_message(char *str, t_philosopher *philo);

// init
int						init_fork(t_table *table);
int						init_philosopher(t_table *table);
void					init_data(t_table *table, char **av);

// routine
void					*philosopher_routine(void *pointer);

// clear
void					clear_fork(t_table *table, int forks_num);
void					clear_mutex(t_table *table);

#endif