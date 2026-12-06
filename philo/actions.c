/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:16:41 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:16:42 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, "has taken a fork");
	}
}

void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = get_time_ms();
	philo->meals_count++;
	pthread_mutex_unlock(&philo->meal_lock);
	print_action_eat(philo, "is eating");
	ph_usleep(philo->data->time.eat, philo->data);
}

void	put_down_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	sleep_philo(t_philo *philo)
{
	print_action(philo, "is sleeping");
	ph_usleep(philo->data->time.sleep, philo->data);
}

void	think(t_philo *philo)
{
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	long	think_time;

	time_to_die = philo->data->time.die;
	time_to_eat = philo->data->time.eat;
	time_to_sleep = philo->data->time.sleep;
	print_action(philo, "is thinking");
	if (philo->data->philo_count % 2 != 0)
	{
		think_time = time_to_die - time_to_eat - time_to_sleep;
		if (think_time < 0)
			think_time = 0;
		ph_usleep(think_time * 0.42, philo->data);
	}
	else
	{
		ph_usleep(1, philo->data);
	}
}
