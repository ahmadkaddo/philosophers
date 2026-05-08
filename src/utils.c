/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaddo <akaddo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 20:41:30 by akaddo            #+#    #+#             */
/*   Updated: 2026/05/08 10:37:20 by akaddo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	clean_sim(t_sim *sim)
{
	int	i;

	if (!sim)
		return ;
	i = 0;
	while (i < sim->forks_init)
		pthread_mutex_destroy(&sim->forks[i++]);
	i = 0;
	while (i < sim->nb_philos)
	{
		if (sim->philos)
			pthread_mutex_destroy(&sim->philos[i].meal_lock);
		i++;
	}
	if (sim->print_init)
		pthread_mutex_destroy(&sim->print_lock);
	if (sim->stop_init)
		pthread_mutex_destroy(&sim->stop_lock);
	if (sim->start_init)
		pthread_mutex_destroy(&sim->start_lock);

	if (sim->forks)
		free(sim->forks);
	if (sim->philos)
		free(sim->philos);
}

static int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return (1);
		i++;
	}
	if (s1[i] != s2[i])
		return (1);
	return (0);
}

void	print_status(t_philo *philo, char *msg)
{
	long	timestamp;

	pthread_mutex_lock(&philo->sim->print_lock);
	pthread_mutex_lock(&philo->sim->stop_lock);
	if (philo->sim->stop_sim && ft_strcmp(msg, "died") != 0)
	{
		pthread_mutex_unlock(&philo->sim->stop_lock);
		pthread_mutex_unlock(&philo->sim->print_lock);
		return ;
	}
	timestamp = get_time_ms() - philo->sim->start_time;
	printf("%ld %d %s\n", timestamp, philo->id, msg);
	pthread_mutex_unlock(&philo->sim->stop_lock);
	pthread_mutex_unlock(&philo->sim->print_lock);
}

int	sim_stopped(t_sim *sim)
{
	int	stop;

	pthread_mutex_lock(&sim->stop_lock);
	stop = sim->stop_sim;
	pthread_mutex_unlock(&sim->stop_lock);
	return (stop);
}

int	lock_fork(t_philo *p, pthread_mutex_t *fork)
{
	if (sim_stopped(p->sim))
		return (0);
	pthread_mutex_lock(fork);
	if (sim_stopped(p->sim))
	{
		pthread_mutex_unlock(fork);
		return (0);
	}
	print_status(p, "has taken a fork");
	return (1);
}
