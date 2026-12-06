/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:15:15 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:15:16 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	print_action(t_philo *philo, char *msg)
{
	long	timestamp;
	long	current_time;

	if (simulation_stopped(philo->data))
		return ;
	pthread_mutex_lock(&philo->data->print_lock);
	if (!simulation_stopped(philo->data))
	{
		current_time = get_time_ms();
		timestamp = current_time - philo->data->mission_start_time;
		printf("%ld %d %s\n", timestamp, philo->id, msg);
	}
	pthread_mutex_unlock(&philo->data->print_lock);
}

void	print_action_eat(t_philo *philo, char *msg)
{
	long	timestamp;
	long	current_time;

	if (simulation_stopped(philo->data))
		return ;
	pthread_mutex_lock(&philo->data->print_lock);
	if (!simulation_stopped(philo->data))
	{
		current_time = get_time_ms();
		timestamp = current_time - philo->data->mission_start_time;
		printf(P_PURPLE"%ld %d %s\n"RESET, timestamp, philo->id, msg);
	}
	pthread_mutex_unlock(&philo->data->print_lock);
}

void	ph_usleep(size_t ms, t_data *data)
{
	size_t	start_time;
	size_t	current_time;
	size_t	time;

	start_time = get_time_ms();
	while (1)
	{
		if (simulation_stopped(data))
			break ;
		current_time = get_time_ms();
		time = current_time - start_time;
		if (time >= ms)
			break ;
		usleep(50);
	}
}
