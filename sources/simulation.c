/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 18:59:39 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/12 20:59:23 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	one_philo(t_philo *philo)
{
	write_status(philo, FORK);
	while (!get_int(&philo->table->mtx, &philo->table->end_sim))
		usleep(200);
}

void	eat(t_philo *philo)
{
	ft_mutex(&philo->left_fork->fork, LOCK);
	write_status(philo, FORK);
	ft_mutex(&philo->right_fork->fork, LOCK);
	write_status(philo, FORK);
	set_long(&philo->mtx, &philo->last_meal_time,
		(get_time_in(MILLISECONDS) - philo->table->start_sim));
	philo->num_meals++;
	write_status(philo, EAT);
	better_usleep(philo, philo->table->time_to_eat);
	if (philo->table->meal_limit > 0
		&& philo->num_meals == philo->table->meal_limit)
		set_int(&philo->mtx, &philo->is_full, 1);
	ft_mutex(&philo->left_fork->fork, UNLOCK);
	ft_mutex(&philo->right_fork->fork, UNLOCK);
}

void	think(t_philo *philo)
{
	write_status(philo, THINK);
	if (philo->table->num_philos % 2)
		better_usleep(philo, 30000);
}

void	desynchro(t_philo *philo)
{
	if (!philo->table->num_philos % 2)
	{
	}
	else
	{
		if (philo->id % 2)
			think(philo);
	}
}

void	*simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_threads(philo->table);
	desynchro(philo);
	if (philo->table->num_philos == 1)
		one_philo(philo);
	else
	{
		while (!get_int(&philo->table->mtx, &philo->table->end_sim))
		{
			if (philo->is_full)
				break ;
			eat(philo);
			write_status(philo, SLEEP);
			better_usleep(philo, philo->table->time_to_sleep);
			think(philo);
		}
	}
	return (NULL);
}
