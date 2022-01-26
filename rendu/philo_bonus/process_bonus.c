/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/18 17:57:44 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/27 00:25:14 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	create_threads(t_philo *philo)
{
	if (pthread_create(&(philo->death), NULL, \
	(void *)&death_thread, (void *)philo))
		return (1);
	pthread_detach(philo->death);
	return (0);
}

void	*death_thread(void *arg)
{
	t_philo		*tmp;
	long long	elapsed;

	tmp = (t_philo *)arg;
	while (1)
	{
		// if ((tmp->params->nb_philo_unrested == 0) || tmp->finish_eating) // non vu unrested
		// 	exit(0);
		if (tmp->start_time)
		{
			elapsed = elapsed_ms(tmp->start_time, ft_get_time());
			if (elapsed > tmp->params->ms_to_die)
			{
				// sem_wait(tmp->params->sem_global);
				tmp->elapsed_time = elapsed;
				// sem_post(tmp->params->sem_global);
				display_log(tmp->params, tmp, DIED);
				exit(1);
			}
		}
		usleep(1000);
	}
	// if (!tmp->params->valid || !tmp->params->nb_philo_unrested) // unrested non vue ...
	// {
	// 	sem_unlink("/print");
	// 	sem_unlink("/global");
	// }
	// sem_unlink("/fork");
	return (NULL);
}

void	*philo_process(void *arg)
{
	t_philo		*tmp;

	tmp = (t_philo *)arg;
	if (tmp->id > (tmp->params->nb_of_philo / 2))
	  	usleep(tmp->params->ms_to_eat * 100);
	// if (!tmp->params->top_time)
	// 	tmp->params->top_time = ft_get_time();
	if (!tmp->start_time)
		tmp->start_time = ft_get_time();
	while (!tmp->died && tmp->params->valid && !tmp->finish_eating)
	{
		if (check_rested_philo(tmp))
			break ;
		if (tmp->state == THINKING)
			eating_state(tmp);
		else if (tmp->state == EATING)
			sleeping_state(tmp);
		else if (tmp->state == SLEEPING)
			thinking_state(tmp);
	}
	sem_unlink("/fork");
	return (NULL);
}
