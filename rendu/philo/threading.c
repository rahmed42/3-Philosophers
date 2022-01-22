/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threading.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/18 17:57:44 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/22 14:46:56 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	create_threads(t_params *params, t_philo *philo)
{
	t_philo		*tmp_philo;
	int			i;

	i = 0;
	tmp_philo = philo;
	while (i < params->nb_of_philo)
	{
		if (pthread_create(&(tmp_philo->thread), NULL, \
		(void *)&philo_thread, (void *)tmp_philo))
			return (1);
		if (pthread_create(&(tmp_philo->death), NULL, \
		(void *)&death_thread, (void *)tmp_philo))
			return (1);
		tmp_philo = tmp_philo->next;
		++i;
	}
	params->begin = 1;
	params->beginning_time = ft_get_time();
	while (params->begin < params->nb_of_philo)
		params->begin += 2;
	usleep(1000);
	params->begin = 0;
	while (params->begin < params->nb_of_philo)
		params->begin += 2;
	return (0);
}

void	*death_thread(void *arg)
{
	t_philo		*tmp;
	long long	elapsed;

	tmp = (t_philo *)arg;
	while (1)
	{
		if (tmp->params->nb_philo_unrested == 0)
			return (NULL);
		if (tmp->start_time)
		{
			elapsed = elapsed_ms(tmp->start_time, ft_get_time());
			if (elapsed > tmp->params->ms_to_die)
			{
				pthread_mutex_lock(&tmp->params->global_mutex);
				tmp->elapsed_time = elapsed;
				pthread_mutex_unlock(&tmp->params->global_mutex);
				display_log(tmp->params, tmp, DIED);
				return (NULL);
			}
		}
		usleep(1000);
	}
	return (NULL);
}

void	*philo_thread(void *arg)
{
	t_philo		*tmp;

	tmp = (t_philo *)arg;
	while (tmp->params->begin < tmp->id)
		usleep(1000);
	if (tmp->id % 2 == 0)
		usleep(1000);
	if (!tmp->start_time)
		tmp->start_time = ft_get_time();
	while (!tmp->died && tmp->params->valid && !tmp->finish_eating)
	{
		if (tmp->params->check_eat && \
		(tmp->nb_eat >= tmp->params->nb_times_each_eat))
		{
			pthread_mutex_lock(&tmp->params->global_mutex);
			--tmp->params->nb_philo_unrested;
			tmp->finish_eating = 1;
			pthread_mutex_unlock(&tmp->params->global_mutex);
			return (NULL);
		}
		if (tmp->state == THINKING && !tmp->died && tmp->params->valid)
		{
			tmp->state = EATING;
			pthread_mutex_lock(&tmp->left_fork_mutex);
			display_log(tmp->params, tmp, LFORK);
			pthread_mutex_lock(tmp->right_fork_mutex);
			display_log(tmp->params, tmp, RFORK);
			tmp->start_time = ft_get_time();
			display_log(tmp->params, tmp, EAT);
			ft_wait_timer_ms(tmp->params->ms_to_eat);
			tmp->nb_eat++;
			pthread_mutex_unlock(&tmp->left_fork_mutex);
			pthread_mutex_unlock(tmp->right_fork_mutex);
		}
		else if (tmp->state == EATING && !tmp->died && tmp->params->valid)
		{
			tmp->state = SLEEPING;
			display_log(tmp->params, tmp, SLEEP);
			ft_wait_timer_ms(tmp->params->ms_to_sleep);
		}
		else if (tmp->state == SLEEPING && !tmp->died && tmp->params->valid)
		{
			tmp->state = THINKING;
			display_log(tmp->params, tmp, THINK);
		}
	}
	return (NULL);
}
