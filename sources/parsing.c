/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 21:12:21 by pschmunk          #+#    #+#             */
/*   Updated: 2024/06/10 20:05:12 by pschmunk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	is_num(char *str, int anum)
{
	int	i;

	i = 0;
	if (str[0] == '-')
	{
		printf("Error\nArgument %d is negative.\n", anum);
		return (0);
	}
	if (str[0] == '+')
		i++;
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9' || str[i] == '+')
		{
			printf("Error\nArgument %d is not a number.\n", anum);
			return (0);
		}
		i++;
	}
	return (1);
}

int	bigger_than_zero(char *str, int anum)
{
	int	num;

	if (!is_num(str, anum))
		return (0);
	num = ft_atol(str);
	if (num == 0)
	{
		printf("Error\nArgument %d has to be bigger than 0.\n", anum);
		return (0);
	}
	return (1);
}

int	bigger_than_intmax(t_table *table)
{
	if (table->num_philos > INT_MAX || table->time_until_dead > INT_MAX
		|| table->time_to_eat > INT_MAX || table->time_to_sleep > INT_MAX
		|| table->meal_limit > INT_MAX)
	{
		printf("Error\nArgument can't be bigger than 2147483647");
		return (1);
	}
	return (0);
}

int	timestamp_is_invalid(t_table *table)
{
	if (table->time_until_dead < 60 || table->time_to_eat < 60
		|| table->time_to_sleep < 60)
	{
		printf("Error\n");
		printf("Argument 2, 3 and 4 need to be bigger than or equal to 60");
		return (1);
	}
	return (0);
}

int	parse_input(t_table *table, int ac, char **input)
{
	if (bigger_than_zero(input[1], 1) && is_num(input[2], 2)
		&& is_num(input[3], 3) && is_num(input[4], 4))
	{
		if (ac == 6 && !bigger_than_zero(input[5], 5))
			return (0);
		table->num_philos = ft_atol(input[1]);
		table->time_until_dead = ft_atol(input[2]);
		table->time_to_eat = ft_atol(input[3]) * 1000;
		table->time_to_sleep = ft_atol(input[4]) * 1000;
		if (input[5])
			table->meal_limit = ft_atol(input[5]);
		else
			table->meal_limit = -1;
		if (bigger_than_intmax(table))
			return (0);
		if (timestamp_is_invalid(table))
			return (0);
		return (1);
	}
	return (0);
}
