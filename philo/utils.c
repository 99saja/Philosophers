/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:14:59 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:15:00 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ph_is_valid_number(char *str)
{
	int	i;

	if (!str || !*str)
		return (FAILURE);
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+')
		i++;
	if (!(str[i] >= '0' && str[i] <= '9'))
		return (FAILURE);
	while (str[i] >= '0' && str[i] <= '9')
		i++;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] != '\0')
		return (FAILURE);
	return (SUCCESS);
}

long	ph_atoi_strict(char *str)
{
	long	result;
	int		i;
	int		sign;

	sign = 1;
	result = 0;
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		if (result > INT_MAX)
			return (-1);
		i++;
	}
	return (result * sign);
}

void	print_ansix(void)
{
	printf(P_ORCHID_1 ",------. ,--.  ,--.,--.,--.    ,-----. \n" RESET);
	printf(P_ORCHID_2 "|  .--. '|  '--'  ||  ||  |   '  .-.  '\n" RESET);
	printf(P_ORCHID_3 "|  '--' ||  .--.  ||  ||  |   |  | |  |\n" RESET);
	printf(P_ORCHID_4 "|  | --' |  |  |  ||  ||  '--.'  '-'  '\n" RESET);
	printf(P_ORCHID_5 "`--'     `--'  `--'`--'`-----' `-----'\n" RESET);
	printf("\n");
}

void	print_msg_error(char *msg)
{
	int	len;

	if (!msg)
		return ;
	len = 0;
	while (msg[len])
		len++;
	write(2, "Error: ", 7);
	write(2, msg, len);
	write(2, "\n", 1);
}
