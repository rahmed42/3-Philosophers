/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/08 11:24:29 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/18 17:54:28 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void display_log(t_params *params, t_philo *philo, int err)
{
	t_philo		*tmp;

	tmp = philo;
	pthread_mutex_lock(&params->print_mutex);
	if (params->valid)
	{
		if (err == DIED)
			printf("\033[1;31m%lldms ~ Philo %d : died\n\033[0;41m~~~ starved %dms overflow ~~~\033[0m\n", ft_get_time() - params->beginning_time, philo->id, philo->elapsed_time - params->ms_to_die);
		if (err == LFORK)
			printf("\033[1;34m%lldms ~ Philo %d : has taken a fork\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == 	RFORK)
			printf("\033[0;36m%lldms ~ Philo %d : has taken a fork\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == EAT)
			printf("\033[1;32m%lldms ~ Philo %d : is eating\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == SLEEP)
			printf("\033[0;33m%lldms ~ Philo %d : is sleeping\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == THINK)
			printf("\033[0;35m%lldms ~ Philo %d : is thinking\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
	}
	if (err == DIED)
	{
		params->valid = 0;
		philo->died = 1;
	}
	else
		pthread_mutex_unlock(&params->print_mutex);
}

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
			// philo->died = 1;
			display_log(philo->params, philo, DIED);
			// philo->params->valid = 0;
			return (ms);
		}
		usleep(500);
		ms = elapsed_ms(start, ft_get_time());
	}
	return (ms);
}
