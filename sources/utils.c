/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 21:12:37 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/12 20:39:12 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long	ft_atol(char *str)
{
	int		i;
	long	res;

	i = 0;
	res = 0;
	if (str[0] == '+')
		i++;
	while (str[i] != '\0')
	{
		res = res * 10;
		res = res + (str[i] - 48);
		i++;
	}
	return (res);
}

void	*ft_malloc(size_t bytes)
{
	void	*ptr;

	ptr = malloc(bytes);
	if (!ptr)
		return (NULL);
	return (ptr);
}

void	write_status(t_philo *philo, t_action action)
{
	long	timestamp;

	timestamp = get_time_in(MILLISECONDS) - philo->table->start_sim;
	ft_mutex(&philo->table->mtx, LOCK);
	if (action == DEAD)
		printf("\033[31m%ld %d died\033[0m\n", timestamp, philo->id);
	if (!philo->table->end_sim)
	{
		if (action == FORK)
			printf("%ld %d has taken a fork\n", timestamp, philo->id);
		else if (action == EAT)
			printf("%ld %d is eating\n", timestamp, philo->id);
		else if (action == SLEEP)
			printf("%ld %d is sleeping\n", timestamp, philo->id);
		else if (action == THINK)
			printf("%ld %d is thinking\n", timestamp, philo->id);
	}
	ft_mutex(&philo->table->mtx, UNLOCK);
}

long	get_time_in(t_seconds_unit seconds_unit)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		printf("Potential Bug! Gettimeofday failed!\n");
	if (seconds_unit == MICROSECONDS)
		return ((tv.tv_sec * 1e6) + tv.tv_usec);
	else if (seconds_unit == MILLISECONDS)
		return ((tv.tv_sec * 1e3) + (tv.tv_usec / 1e3));
	else if (seconds_unit == SECONDS)
		return (tv.tv_sec + (tv.tv_usec / 1e6));
	else
		printf("Potentail Bug! Wrong second_unit!\n");
	return (9999);
}

void	better_usleep(t_philo *philo, long action_time)
{
	long	start;
	long	rem;

	if (!get_int(&philo->table->mtx, &philo->table->end_sim))
	{
		start = get_time_in(MICROSECONDS);
		while (get_time_in(MICROSECONDS) - start <= action_time)
		{
			if (get_int(&philo->table->mtx, &philo->table->end_sim))
				break ;
			rem = action_time - (get_time_in(MICROSECONDS) - start);
			if (rem < 1000)
				usleep(action_time / 2);
			else
				while (get_time_in(MICROSECONDS) - start <= action_time)
					;
		}
	}
}
