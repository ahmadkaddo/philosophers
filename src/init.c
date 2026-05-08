/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaddo <akaddo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 20:26:04 by akaddo            #+#    #+#             */
/*   Updated: 2026/05/08 10:40:19 by akaddo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_sim(t_sim *sim)
{
	sim->forks = malloc(sizeof(pthread_mutex_t) * (sim->nb_philos));
	if (!sim->forks)
		return (0);
	sim->philos = malloc(sizeof(t_philo) * (sim->nb_philos));
	if (!sim->philos)
	{
		free(sim->forks);
		return (0);
	}
	return (1);
}

static int	init_mutexes(t_sim *sim)
{
	int	i;

	if (pthread_mutex_init(&sim->print_lock, NULL) != 0)
		return (0);
	sim->print_init = 1;
	if (pthread_mutex_init(&sim->stop_lock, NULL) != 0)
		return (0);
	sim->stop_init = 1;
	if (pthread_mutex_init(&sim->start_lock, NULL) != 0)
		return (0);
	sim->start_init = 1;
	i = 0;
	while (i < sim->nb_philos)
	{
		if (pthread_mutex_init(&sim->forks[i], NULL) != 0)
			return (0);
		sim->forks_init++;
		i++;
	}
	return (1);
}

static int	init_philos(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->nb_philos)
	{
		sim->philos[i].id = i + 1;
		sim->philos[i].meals_eaten = 0;
		sim->philos[i].last_meal = 0;
		sim->philos[i].is_full = 0;
		sim->philos[i].sim = sim;
		if (pthread_mutex_init(&sim->philos[i].meal_lock, NULL) != 0)
			return (0);
		sim->philos[i].left_fork = &sim->forks[i];
		sim->philos[i].right_fork = &sim->forks[(i + 1) % sim->nb_philos];
		i++;
	}
	return (1);
}

int	start_init(t_sim *sim)
{
	if (!init_sim(sim))
		return (0);
	if (!init_mutexes(sim))
	{
		clean_sim(sim);
		return (0);
	}
	if (!init_philos(sim))
	{
		clean_sim(sim);
		return (0);
	}
	return (1);
}
