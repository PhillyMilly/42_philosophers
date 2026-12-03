/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread_op.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 19:49:57 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/04 21:06:18 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	pthread_check(int invalid, char *type, char *op)
{
	if (invalid)
		printf("Potential Bug! Operation(%s) didn't work for %s!", op, type);
	else
		return ;
}

void	ft_mutex(pthread_mutex_t *mtx, t_op op)
{
	if (op == INIT)
		pthread_check(pthread_mutex_init(mtx, NULL), "mutex", "INIT");
	else if (op == DESTROY)
		pthread_check(pthread_mutex_destroy(mtx), "mutex", "DESTROY");
	else if (op == LOCK)
		pthread_check(pthread_mutex_lock(mtx), "mutex", "LOCK");
	else if (op == UNLOCK)
		pthread_check(pthread_mutex_unlock(mtx), "mutex", "UNLOCK");
	else
		printf("Potential Bug! Wrong operation for mutex!\n");
}

void	ft_thread(pthread_t *thread, void *(*f)(void *), void *data, t_op op)
{
	if (op == CREATE)
		pthread_check(pthread_create(thread, NULL, f, data),
			"thread", "CREATE");
	else if (op == JOIN)
		pthread_check(pthread_join(*thread, NULL), "thread", "JOIN");
	else if (op == DETACH)
		pthread_check(pthread_detach(*thread), "thread", "DETACH");
	else
		printf("Potential Bug! Wrong operation for thread!\n");
}

void	ft_threads(t_table *table, void *(*f)(void *), t_op op)
{
	int	i;

	i = 0;
	while (i < table->num_philos)
	{
		ft_thread(&table->philos[i].tid, f, &table->philos[i], op);
		usleep(100);
		i++;
	}
}

void	wait_all_threads(t_table *table)
{
	while (!get_int(&table->mtx, &table->all_threads_rdy))
		;
}
