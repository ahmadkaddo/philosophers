/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaddo <akaddo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 19:55:19 by akaddo            #+#    #+#             */
/*   Updated: 2026/04/27 12:07:37 by akaddo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_digit_str(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	if (str[0] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	ft_atoi_pos(char *str)
{
	int	i;
	int	val;
	int	digit;

	i = 0;
	val = 0;
	if (str[0] == '+')
		i++;
	while (str[i] && (str[i] >= '0' && str[i] <= '9'))
	{
		digit = str[i] - '0';
		if (val > (INT_MAX - digit) / 10)
			return (0);
		val = val * 10 + digit;
		i++;
	}
	if (val > INT_MAX)
		return (0);
	return (val);
}
static int	validator(char **av)
{
	int	i;

	i = 1;
	while (av[i])
	{
		if (!is_digit_str(av[i]))
			return (0);
		i++;
	}
	return (1);
}

static void	fill_table(int ac, char **av, t_sim *sim)
{
	sim->nb_philos = ft_atoi_pos(av[1]);
	sim->time_to_die = ft_atoi_pos(av[2]);
	sim->time_to_eat = ft_atoi_pos(av[3]);
	sim->time_to_sleep = ft_atoi_pos(av[4]);
	if (ac == 6)
		sim->must_eat = ft_atoi_pos(av[5]);
	else
		sim->must_eat = -1;
}

int	start_parsing(int ac, char **av, t_sim *sim)
{
	if (ac != 5 && ac != 6)
		return (0);
	if (!validator(av))
		return (0);
	sim->forks = NULL;
	sim->philos = NULL;
	sim->stop_sim = 0;
	sim->forks_init = 0;
	sim->philos_init = 0;
	sim->print_init = 0;
	sim->stop_init = 0;
	fill_table(ac, av, sim);
	if (sim->nb_philos <= 0 || sim->time_to_die <= 0 || sim->time_to_eat <= 0
		|| sim->time_to_sleep <= 0 || (ac == 6 && sim->must_eat <= 0))
		return (0);
	return (1);
}
