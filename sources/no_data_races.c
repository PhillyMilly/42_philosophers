/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   no_data_races.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/20 18:38:43 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/12 20:43:04 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	set_int(pthread_mutex_t *mtx, int *dst, int val)
{
	ft_mutex(mtx, LOCK);
	*dst = val;
	ft_mutex(mtx, UNLOCK);
}

int	get_int(pthread_mutex_t *mtx, int *val)
{
	int	res;

	ft_mutex(mtx, LOCK);
	res = *val;
	ft_mutex(mtx, UNLOCK);
	return (res);
}

void	set_long(pthread_mutex_t *mtx, long *dst, long val)
{
	ft_mutex(mtx, LOCK);
	*dst = val;
	ft_mutex(mtx, UNLOCK);
}

long	get_long(pthread_mutex_t *mtx, long *val)
{
	long	res;

	ft_mutex(mtx, LOCK);
	res = *val;
	ft_mutex(mtx, UNLOCK);
	return (res);
}
