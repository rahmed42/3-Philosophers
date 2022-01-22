/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threading.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/18 17:57:44 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/22 21:29:32 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	init_philo(t_params *params, t_philo *philo, t_philo *tmp_philo, int nb)
{
	while (nb <= params->nb_of_philo)
	{
		tmp_philo->id = nb;
		tmp_philo->state = THINKING;
		tmp_philo->params = params;
		if (pthread_mutex_init(&tmp_philo->left_fork_mutex, NULL) || \
		pthread_mutex_init(&params->print_mutex, NULL) || \
		pthread_mutex_init(&params->global_mutex, NULL))
			return (1);
		if (nb < params->nb_of_philo)
		{
			tmp_philo->next = (t_philo *)malloc(sizeof(t_philo));
			if (!tmp_philo->next)
				return (1);
			memset(tmp_philo->next, 0, sizeof(t_philo));
			tmp_philo = tmp_philo->next;
		}
		else
		{
			tmp_philo->next = philo;
			tmp_philo = philo;
		}
		++nb;
	}
	return (0);
}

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
	params->top_time = ft_get_time();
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
		if (check_rested_philo(tmp))
			return (NULL);
		if (tmp->state == THINKING && !tmp->died && tmp->params->valid)
			thinking_state(tmp);
		else if (tmp->state == EATING && !tmp->died && tmp->params->valid)
			eating_state(tmp);
		else if (tmp->state == SLEEPING && !tmp->died && tmp->params->valid)
			sleeping_state(tmp);
	}
	return (NULL);
}
