/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaddo <akaddo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 21:04:53 by akaddo            #+#    #+#             */
/*   Updated: 2026/05/08 10:15:38 by akaddo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	take_forks(t_philo *p)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (p->id % 2 == 0)
	{
		first = p->left_fork;
		second = p->right_fork;
	}
	else
	{
		first = p->right_fork;
		second = p->left_fork;
	}
	if (!lock_fork(p, first))
		return (0);
	usleep(1000);
	if (!lock_fork(p, second))
	{
		pthread_mutex_unlock(first);
		return (0);
	}
	return (1);
}

static int	eat(t_philo *philo)
{
	if (!take_forks(philo))
		return (0);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = get_time_ms();
	pthread_mutex_unlock(&philo->meal_lock);
	print_status(philo, "is eating");
	ft_sleep(philo->sim->time_to_eat, philo->sim);
	pthread_mutex_lock(&philo->meal_lock);
	philo->meals_eaten++;
	if (philo->sim->must_eat != -1
		&& philo->meals_eaten >= philo->sim->must_eat)
		philo->is_full = 1;
	pthread_mutex_unlock(&philo->meal_lock);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
	return (1);
}

static void	init_philo_start(t_philo *philo)
{
	pthread_mutex_lock(&philo->sim->start_lock);
	pthread_mutex_unlock(&philo->sim->start_lock);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = philo->sim->start_time;
	pthread_mutex_unlock(&philo->meal_lock);
	if (philo->id % 2 == 0)
		usleep(1000);
}

static int	solo_philo(t_philo *philo)
{
	if (philo->sim->nb_philos == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
		ft_sleep(philo->sim->time_to_die, philo->sim);
		pthread_mutex_lock(&philo->sim->stop_lock);
		philo->sim->stop_sim = 1;
		pthread_mutex_unlock(&philo->sim->stop_lock);
		pthread_mutex_lock(&philo->sim->print_lock);
		printf("%ld %d died\n", get_time_ms() - philo->sim->start_time,
			philo->id);
		pthread_mutex_unlock(&philo->sim->print_lock);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	return (0);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	init_philo_start(philo);
	if (solo_philo(philo))
		return (NULL);
	while (!sim_stopped(philo->sim))
	{
		if (!eat(philo))
			break ;
		print_status(philo, "is sleeping");
		ft_sleep(philo->sim->time_to_sleep, philo->sim);
		print_status(philo, "is thinking");
		usleep(500);
	}
	return (NULL);
}
