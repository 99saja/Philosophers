/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:16:11 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:16:12 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	all_ate_enough(t_data *data)
{
	size_t	i;
	int		count;

	if (data->meals_required == -1)
		return (0);
	count = 0;
	i = 0;
	while (i < data->philo_count)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		if (data->philos[i].meals_count >= (int)data->meals_required)
			count++;
		pthread_mutex_unlock(&data->philos[i].meal_lock);
		i++;
	}
	return (count == (int)data->philo_count);
}

static int	check_death(t_data *data, int i)
{
	long	current;
	long	last;
	long	time;

	pthread_mutex_lock(&data->philos[i].meal_lock);
	last = data->philos[i].last_meal;
	current = get_time_ms();
	pthread_mutex_unlock(&data->philos[i].meal_lock);
	time = current - last;
	if (time > (long)data->time.die)
	{
		pthread_mutex_lock(&data->death_lock);
		data->simulation_stop = 1;
		pthread_mutex_unlock(&data->death_lock);
		pthread_mutex_lock(&data->print_lock);
		printf(P_ORCHID_5"%ld %d died \n"RESET,
			current - data->mission_start_time, data->philos[i].id);
		pthread_mutex_unlock(&data->print_lock);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;
	size_t	i;

	data = (t_data *)arg;
	while (1)
	{
		i = 0;
		while (i < data->philo_count)
		{
			if (check_death(data, i))
				return (NULL);
			i++;
		}
		if (all_ate_enough(data))
		{
			pthread_mutex_lock(&data->death_lock);
			data->simulation_stop = 1;
			pthread_mutex_unlock(&data->death_lock);
			return (NULL);
		}
		usleep(500);
	}
	return (NULL);
}
