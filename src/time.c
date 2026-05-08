/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaddo <akaddo@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 20:49:57 by akaddo            #+#    #+#             */
/*   Updated: 2026/05/05 15:06:24 by akaddo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		return (0);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	ft_sleep(long time_in_ms, t_sim *sim)
{
	long	start;

	start = get_time_ms();
	while ((get_time_ms() - start) < time_in_ms)
	{
		if (sim_stopped(sim))
			break;
		usleep(200);
	}
}
