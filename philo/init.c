/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:16:24 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:16:25 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	philo_init(t_data *data)
{
	size_t	i;

	data->philos = malloc(sizeof(t_philo) * data->philo_count);
	if (!data->philos)
	{
		print_msg_error("Memory allocation failed for philosophers👩🏻‍🔬");
		return (FAILURE);
	}
	i = 0;
	while (i < data->philo_count)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_count = 0;
		data->philos[i].last_meal = data->mission_start_time;
		data->philos[i].data = data;
		if (pthread_mutex_init(&data->philos[i].meal_lock, NULL) != 0)
		{
			print_msg_error("Mutex initialization failed for meal lock🍽️");
			return (FAILURE);
		}
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->philo_count];
		i++;
	}
	return (SUCCESS);
}

static int	forks_init(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			print_msg_error("Mutex initialization failed for fork🍴");
			return (FAILURE);
		}
		i++;
	}
	return (SUCCESS);
}

int	init_data(t_data *data)
{
	data->philos = NULL;
	data->forks = NULL;
	data->mission_start_time = get_time_ms();
	data->forks = malloc(sizeof(pthread_mutex_t) * data->philo_count);
	if (!data->forks)
	{
		print_msg_error("Memory allocation failed for forks🍴");
		return (FAILURE);
	}
	if (forks_init(data) == FAILURE)
		return (FAILURE);
	if (pthread_mutex_init(&data->print_lock, NULL) != 0)
	{
		print_msg_error("Mutex initialization failed for print lock🖨️");
		return (FAILURE);
	}
	if (pthread_mutex_init(&data->death_lock, NULL) != 0)
	{
		print_msg_error("Mutex initialization failed for death lock💀");
		return (FAILURE);
	}
	if (philo_init(data) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}
