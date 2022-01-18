/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/08 11:24:29 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/18 16:49:53 by rahmed           ###   ########.fr       */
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

int	ft_wait_timer_ms(long timerms, t_philo *philo)
{
	int			ms;
	long long	start;
	long long	elapsed;

	ms = 0;
	start = ft_get_time();
	while (ms < timerms)
	{
		elapsed = elapsed_ms(philo->start_time, ft_get_time());
		if (elapsed > philo->params->ms_to_die)
		{
			philo->elapsed_time = elapsed;
			philo->died = 1;
			display_log(philo->params, philo, DIED);
			philo->params->valid = 0;
			return (ms);
		}
		usleep(1000);
		ms = elapsed_ms(start, ft_get_time());
	}
	return (ms);
}
