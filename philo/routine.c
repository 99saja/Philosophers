/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:15:33 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:15:34 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	simulation_stopped(t_data *data)
{
	int	stop;

	pthread_mutex_lock(&data->death_lock);
	stop = data->simulation_stop;
	pthread_mutex_unlock(&data->death_lock);
	return (stop);
}

void	one_philo_routine(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_action(philo, "has taken a fork");
	ph_usleep(philo->data->time.die, philo->data);
	pthread_mutex_unlock(philo->left_fork);
}

static void	philo_actions(t_philo *philo)
{
	if (simulation_stopped(philo->data))
		return ;
	take_forks(philo);
	if (simulation_stopped(philo->data))
	{
		put_down_forks(philo);
		return ;
	}
	eat(philo);
	put_down_forks(philo);
	if (simulation_stopped(philo->data))
		return ;
	sleep_philo(philo);
	if (simulation_stopped(philo->data))
		return ;
	think(philo);
}

void	*philos_routine(void *str)
{
	t_philo	*philo;

	philo = (t_philo *)str;
	if (philo->data->philo_count == 1)
	{
		one_philo_routine(philo);
		return (NULL);
	}
	if (philo->id % 2 == 0)
	{
		ph_usleep(philo->data->time.eat / 2, philo->data);
	}
	while (!simulation_stopped(philo->data))
		philo_actions(philo);
	return (NULL);
}
