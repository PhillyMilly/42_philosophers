/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/04 16:44:32 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/12 20:42:59 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>

typedef enum e_action
{
	FORK,
	EAT,
	SLEEP,
	THINK,
	DEAD
}	t_action;

typedef enum e_seconds_unit
{
	MICROSECONDS,
	MILLISECONDS,
	SECONDS
}	t_seconds_unit;

typedef enum e_op
{
	CREATE,
	DETACH,
	JOIN,
	INIT,
	DESTROY,
	LOCK,
	UNLOCK
}	t_op;

typedef struct s_philo	t_philo;

typedef struct s_fork
{
	int				id;
	pthread_mutex_t	fork;
}					t_fork;

typedef struct s_table
{
	int				end_sim;
	int				all_threads_rdy;
	int				num_philos;
	long			meal_limit;
	long			time_until_dead;
	long			time_to_eat;
	long			time_to_sleep;
	long			start_sim;
	t_fork			*forks;
	t_philo			*philos;
	pthread_mutex_t	mtx;
	pthread_t		monitor;
}					t_table;

typedef struct s_philo
{
	int				id;
	int				is_full;
	long			num_meals;
	long			last_meal_time;
	pthread_t		tid;
	t_fork			*left_fork;
	t_fork			*right_fork;
	t_table			*table;
	pthread_mutex_t	mtx;
}					t_philo;

int		parse_input(t_table *table, int ac, char **input);
void	init_data(t_table *table);
void	start_dinner(t_table *table);
void	*simulation(void *data);
void	*monitor_dinner(void *data);
long	ft_atol(char *str);
void	*ft_malloc(size_t bytes);
void	write_status(t_philo *philo, t_action action);
long	get_time_in(t_seconds_unit seconds_unit);
void	better_usleep(t_philo *philo, long action_time);
void	ft_mutex(pthread_mutex_t *mtx, t_op op);
void	ft_thread(pthread_t *thread, void *(*f)(void *), void *data, t_op op);
void	ft_threads(t_table *table, void *(*f)(void *), t_op op);
void	wait_all_threads(t_table *table);
void	set_int(pthread_mutex_t *mtx, int *dst, int val);
int		get_int(pthread_mutex_t *mtx, int *val);
void	set_long(pthread_mutex_t *mtx, long *dst, long val);
long	get_long(pthread_mutex_t *mtx, long *val);

#endif