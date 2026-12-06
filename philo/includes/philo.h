/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sal-bost <sal-bost@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 11:17:02 by sal-bost          #+#    #+#             */
/*   Updated: 2026/04/29 11:17:03 by sal-bost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
//✨ External Functions
# include <string.h>   // memset
# include <stdio.h>    // printf
# include <stdlib.h>   // malloc, free
# include <unistd.h>   // usleep, write
# include <sys/time.h> // gettimeofday
# include <pthread.h>  // pthread_create, pthread_detach,
# include <limits.h>
# include "philo_struct.h"

# define SUCCESS 0
# define FAILURE 1
# define P_ORCHID_1   "\033[38;5;224m"
# define P_ORCHID_2   "\033[38;5;217m"
# define P_ORCHID_3   "\033[38;5;210m"
# define P_ORCHID_4   "\033[38;5;203m"
# define P_ORCHID_5   "\033[38;5;197m"
# define P_PURPLE      "\033[38;5;147m"
# define RESET        "\033[0m"

/* ─── PROTOTYPES ─── */
// philo.c
void	print_msg(char *str);
// parsing.c
int		parse_args(t_data *data, int argc, char **argv);
// init.c
int		init_data(t_data *data);
// routine.c
void	*philos_routine(void *str);
int		simulation_stopped(t_data *data);
// monitor.c
void	*monitor_routine(void *str);
// utils.c
int		simulation_stopped(t_data *data);
void	print_ansix(void);
long	ph_atoi_strict(char *str);
int		ph_is_valid_number(char *str);
int		ph_isdigit(int c);
void	print_msg_error(char *msg);
//time.c
void	print_action(t_philo *philo, char *msg);
long	get_time_ms(void);
void	ph_usleep(size_t ms, t_data *data);
void	print_action_eat(t_philo *philo, char *msg);
//actions.c
void	take_forks(t_philo *philo);
void	eat(t_philo *philo);
void	put_down_forks(t_philo *philo);
void	sleep_philo(t_philo *philo);
void	think(t_philo *philo);
// cleanup.c
void	ph_cleanup(t_data *data);
#endif
