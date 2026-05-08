/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaddo <akaddo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 21:27:32 by akaddo            #+#    #+#             */
/*   Updated: 2026/05/08 10:17:27 by akaddo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_philo *philo)
{
	long	last_meal;

	pthread_mutex_lock(&philo->meal_lock);
	last_meal = philo->last_meal;
	pthread_mutex_unlock(&philo->meal_lock);
	if (last_meal == 0)
		return (0);
	if (get_time_ms() - last_meal >= philo->sim->time_to_die)
	{
		pthread_mutex_lock(&philo->sim->stop_lock);
		if (!philo->sim->stop_sim)
		{
			philo->sim->stop_sim = 1;
			pthread_mutex_lock(&philo->sim->print_lock);
			printf("%ld %d died\n", get_time_ms() - philo->sim->start_time,
				philo->id);
			pthread_mutex_unlock(&philo->sim->print_lock);
		}
		pthread_mutex_unlock(&philo->sim->stop_lock);
		return (1);
	}
	return (0);
}

static int	check_full(t_sim *sim)
{
	int	i;
	int	full_philos;

	i = 0;
	full_philos = 0;
	if (sim->must_eat == -1)
		return (0);
	while (i < sim->nb_philos)
	{
		pthread_mutex_lock(&sim->philos[i].meal_lock);
		if (sim->philos[i].is_full)
			full_philos++;
		pthread_mutex_unlock(&sim->philos[i].meal_lock);
		i++;
	}
	if (full_philos == sim->nb_philos)
	{
		pthread_mutex_lock(&sim->stop_lock);
		sim->stop_sim = 1;
		pthread_mutex_unlock(&sim->stop_lock);
		return (1);
	}
	return (0);
}

void	*ft_monitor(void *arg)
{
	t_sim	*sim;
	int		i;

	sim = (t_sim *)arg;
	pthread_mutex_lock(&sim->start_lock);
	pthread_mutex_unlock(&sim->start_lock);
	while (1)
	{
		usleep(1000);
		i = 0;
		while (i < sim->nb_philos)
		{
			if (check_death(&sim->philos[i]))
				return (NULL);
			i++;
		}
		if (check_full(sim))
			return (NULL);
	}
}
