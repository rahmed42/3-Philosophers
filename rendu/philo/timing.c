/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/08 11:24:29 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/18 21:01:51 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long long	ft_get_time(void)
{
	struct timeval	tp;
	long long		ms;

	gettimeofday(&tp, NULL);
	ms = (tp.tv_sec * 1000) + (tp.tv_usec / 1000);
	return (ms);
}

long long	elapsed_ms(long long start, long long end)
{
	return (end - start);
}

int	ft_wait_timer_ms(long timerms)
{
	int			ms;
	long long	start;
	// long long	elapsed;

	ms = 0;
	start = ft_get_time();
	while (ms < timerms)
	{
		// elapsed = elapsed_ms(philo->start_time, ft_get_time());
		// if (elapsed > philo->params->ms_to_die)
		// {
		// 	pthread_mutex_lock(&philo->death_mutex);
		// 	philo->elapsed_time = elapsed;
		// 	pthread_mutex_unlock(&philo->death_mutex);
		// 	display_log(philo->params, philo, DIED);
		// 	return (ms);
		// }
		usleep(100);
		ms = elapsed_ms(start, ft_get_time());
	}
	return (ms);
}
