/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 21:12:31 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/12 20:43:42 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	start_dinner(t_table *table)
{
	ft_thread(&table->monitor, monitor_dinner, table, CREATE);
	ft_threads(table, simulation, CREATE);
	table->start_sim = get_time_in(MILLISECONDS);
	set_int(&table->mtx, &table->all_threads_rdy, 1);
	ft_threads(table, NULL, JOIN);
	set_int(&table->mtx, &table->end_sim, 1);
	ft_thread(&table->monitor, NULL, NULL, JOIN);
	free(table->philos);
	free(table->forks);
}

int	main(int ac, char **av)
{
	t_table	table;

	if (ac == 5 || ac == 6)
	{
		if (!parse_input(&table, ac, av))
			return (1);
		init_data(&table);
		start_dinner(&table);
	}
	else
		return (write(1, "Error\nWrong number of arguments.\n", 31), 1);
	return (0);
}
