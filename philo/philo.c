/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:15:42 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:15:43 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_msg(char *str)
{
	printf("%s%s%s\n", P_ORCHID_5, str, RESET);
}

static int	create_threads(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				philos_routine, &data->philos[i]) != 0)
		{
			print_msg_error("Failed to create philosopher thread");
			return (FAILURE);
		}
		i++;
	}
	return (SUCCESS);
}

static void	join_threads(t_data *data)
{
	size_t	i;

	i = 0;
	while (i < data->philo_count)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
}

static int	start_simulation(t_data *data)
{
	pthread_t	monitor;

	if (create_threads(data))
		return (FAILURE);
	if (pthread_create(&monitor, NULL, monitor_routine, data) != 0)
	{
		print_msg_error("Failed to create monitor thread");
		return (FAILURE);
	}
	pthread_join(monitor, NULL);
	join_threads(data);
	return (SUCCESS);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 5 && ac != 6)
	{
		print_msg("Usage: ./philo [count] [die] [eat] [sleep] (must_eat)");
		return (FAILURE);
	}
	memset(&data, 0, sizeof(t_data));
	print_ansix();
	if (parse_args(&data, ac, av))
		return (FAILURE);
	if (init_data(&data))
	{
		ph_cleanup(&data);
		return (FAILURE);
	}
	if (start_simulation(&data))
	{
		ph_cleanup(&data);
		return (FAILURE);
	}
	ph_cleanup(&data);
	return (SUCCESS);
}
