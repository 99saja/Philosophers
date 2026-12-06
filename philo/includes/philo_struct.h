/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_struct.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:16:54 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:16:55 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_STRUCT_H
# define PHILO_STRUCT_H
# include <pthread.h>

typedef struct s_data	t_data;

typedef struct s_time
{
	size_t	sleep;
	size_t	eat;
	size_t	die;
}	t_time;

typedef struct s_philo
{
	pthread_t		thread;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	int				id;
	int				meals_count;
	size_t			last_meal;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	size_t			philo_count;
	int				meals_required;
	size_t			mission_start_time;
	size_t			simulation_stop;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	death_lock;
	t_time			time;
	t_philo			*philos;
}	t_data;

#endif