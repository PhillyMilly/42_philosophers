/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/13 20:21:41 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/11 22:05:33 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	init_fork(t_table *table, int i)
{
	table->forks[i].id = i;
	ft_mutex(&table->forks[i].fork, INIT);
}

void	assign_forks(t_table *table, t_philo *philo, t_fork *forks, int pos)
{
	if (philo->id % 2 == 0)
	{
		philo->left_fork = &forks[pos];
		philo->right_fork = &forks[(pos + 1) % table->num_philos];
	}
	else
	{
		philo->left_fork = &forks[(pos + 1) % table->num_philos];
		philo->right_fork = &forks[pos];
	}
}

void	init_philo(t_table *table, int i)
{
	table->philos[i].table = table;
	table->philos[i].id = i + 1;
	table->philos[i].is_full = 0;
	table->philos[i].num_meals = 0;
	table->philos[i].last_meal_time = 0;
	ft_mutex(&table->philos[i].mtx, INIT);
	assign_forks(table, &table->philos[i], table->forks, i);
}

void	init_data(t_table *table)
{
	int	i;

	i = 0;
	table->end_sim = 0;
	table->all_threads_rdy = 0;
	table->philos = ft_malloc(table->num_philos * sizeof(t_philo));
	table->forks = ft_malloc(table->num_philos * sizeof(t_fork));
	ft_mutex(&table->mtx, INIT);
	while (i < table->num_philos)
	{
		init_fork(table, i);
		init_philo(table, i);
		i++;
	}
}
