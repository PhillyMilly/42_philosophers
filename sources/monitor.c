/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/12 20:06:17 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/12 20:54:13 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	is_dead(t_philo *philo)
{
	long	elapsed;

	elapsed = get_time_in(MILLISECONDS)
		- get_long(&philo->mtx, &philo->table->start_sim);
	if (get_int(&philo->mtx, &philo->is_full))
		return (0);
	if (elapsed - get_long(&philo->mtx, &philo->last_meal_time)
		> philo->table->time_until_dead)
		return (1);
	return (0);
}

void	*monitor_dinner(void *data)
{
	int		i;
	t_table	*table;

	table = (t_table *)data;
	wait_all_threads(table);
	while (!get_int(&table->mtx, &table->end_sim))
	{
		i = 0;
		while (i < table->num_philos && !get_int(&table->mtx, &table->end_sim))
		{
			if (is_dead(&table->philos[i]))
			{
				set_int(&table->mtx, &table->end_sim, 1);
				write_status(&table->philos[i], DEAD);
			}
			i++;
		}
	}
	return (NULL);
}
