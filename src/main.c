/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaddo <akaddo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 19:34:24 by akaddo            #+#    #+#             */
/*   Updated: 2026/05/08 10:42:09 by akaddo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	create_threads(t_sim *sim, pthread_t *monitor)
{
	int	i;

	pthread_mutex_lock(&sim->start_lock);
	i = 0;
	while (i < sim->nb_philos)
	{
		if (pthread_create(&sim->philos[i].thread, NULL, routine,
				&sim->philos[i]))
		{
			sim->stop_sim = 1;
			pthread_mutex_unlock(&sim->start_lock);
			return (0);
		}
		i++;
	}
	if (pthread_create(monitor, NULL, ft_monitor, sim))
	{
		sim->stop_sim = 1;
		pthread_mutex_unlock(&sim->start_lock);
		return (0);
	}
	sim->start_time = get_time_ms();
	pthread_mutex_unlock(&sim->start_lock);
	return (1);
}

int	start_simulation(t_sim *sim)
{
	int			i;
	pthread_t	monitor;

	if (!create_threads(sim, &monitor))
		return (0);
	i = 0;
	while (i < sim->nb_philos)
	{
		pthread_join(sim->philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
	return (1);
}

int	main(int ac, char **av)
{
	t_sim	sim;

	if (!start_parsing(ac, av, &sim))
	{
		printf("Error: invalid arguments\n");
		return (1);
	}
	if (!start_init(&sim))
	{
		printf("Error: initialization failed\n");
		return (1);
	}
	if (!start_simulation(&sim))
	{
		printf("Error: simulation failed\n");
		clean_sim(&sim);
		return (1);
	}
	clean_sim(&sim);
	return (0);
}
