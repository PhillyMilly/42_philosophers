# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pschmunk <pschmunk@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/05/26 17:15:13 by pschmunk          #+#    #+#              #
#    Updated: 2024/06/12 20:55:05 by pschmunk         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror -g -fsanitize=address
RM = rm -rf

PHILO = philo

PHILO_SRC =	./sources/data_init.c		\
			./sources/no_data_races.c	\
			./sources/parsing.c			\
			./sources/philo.c			\
			./sources/pthread_op.c		\
			./sources/simulation.c		\
			./sources/utils.c			\
			./sources/monitor.c			\

PHILO_OBJ = $(PHILO_SRC:.c=.o)

all: $(PHILO)

$(PHILO): $(PHILO_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(PHILO_OBJ) $(LIBFT) -o philo

clean:
	$(RM) $(PHILO_OBJ)
fclean: clean
	$(RM) $(PHILO)
re: fclean all