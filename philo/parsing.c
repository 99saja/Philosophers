/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:15:50 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:15:51 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	get_meals(t_data *data, int ac, char **av)
{
	long	meals_required;

	if (ac != 6)
	{
		data->meals_required = -1;
		return (SUCCESS);
	}
	meals_required = ph_atoi_strict(av[5]);
	if (meals_required == -1)
	{
		print_msg_error("must_eat value must not exceed INT_MAX");
		return (FAILURE);
	}
	data->meals_required = (int)meals_required;
	if (data->meals_required <= 0)
	{
		print_msg_error("must_eat value must be positive");
		return (FAILURE);
	}
	return (SUCCESS);
}

static int	validate_values(t_data *data)
{
	if (data->time.sleep <= 0 || data->time.eat <= 0
		|| data->time.die <= 0 || data->philo_count <= 0)
	{
		print_msg_error("values must be positive");
		return (FAILURE);
	}
	if (data->philo_count > 200)
	{
		print_msg_error(" Do not test with more than 200 philosophers.");
		return (FAILURE);
	}
	return (SUCCESS);
}

static int	get_values(t_data *data, int ac, char **av)
{
	long	philo_count;
	long	time_die;
	long	time_eat;
	long	time_sleep;

	philo_count = ph_atoi_strict(av[1]);
	time_die = ph_atoi_strict(av[2]);
	time_eat = ph_atoi_strict(av[3]);
	time_sleep = ph_atoi_strict(av[4]);
	if (philo_count == -1 || time_die == -1
		|| time_eat == -1 || time_sleep == -1)
	{
		print_msg_error("values must not exceed INT_MAX");
		return (FAILURE);
	}
	data->philo_count = (size_t)philo_count;
	data->time.die = (size_t)time_die;
	data->time.eat = (size_t)time_eat;
	data->time.sleep = (size_t)time_sleep;
	if (validate_values(data) == FAILURE)
		return (FAILURE);
	return (get_meals(data, ac, av));
}

int	parse_args(t_data *data, int ac, char **av)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (ph_is_valid_number(av[i]) == FAILURE)
		{
			print_msg_error("arguments must be positive integers");
			return (FAILURE);
		}
		i++;
	}
	if (get_values(data, ac, av) == FAILURE)
		return (FAILURE);
	data->simulation_stop = 0;
	return (SUCCESS);
}
