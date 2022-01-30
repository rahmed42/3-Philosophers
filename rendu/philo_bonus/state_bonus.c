/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/22 21:20:18 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/30 18:50:44 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	check_rested_philo(t_philo *tmp)
{
	if (tmp->params->check_eat && \
	(tmp->nb_eat >= tmp->params->nb_times_each_eat))
	{
		// sem_wait(tmp->params->sem_global);
		// --tmp->params->nb_philo_unrested;
		// printf("%d unrested\n", tmp->params->nb_philo_unrested); // test
		tmp->finish_eating = 1;
		// sem_post(tmp->params->sem_global);
		return (1);
	}
	return (0);
}

void	eating_state(t_philo *tmp)
{
	tmp->state = EATING;
	sem_wait(tmp->params->sem_forks);
	// printf("\033[1;33m--- take fork id%d\033[0m\n", tmp->id); // !
	display_log(tmp->params, tmp, LFORK);
	sem_wait(tmp->params->sem_forks);
	// printf("\033[1;33m--- take fork id%d\033[0m\n", tmp->id); // !
	display_log(tmp->params, tmp, RFORK);
	tmp->start_time = ft_get_time();
	sem_wait(tmp->params->sem_eat_die);
	display_log(tmp->params, tmp, EAT);
	ft_wait_timer_ms(tmp->params->ms_to_eat);
	tmp->nb_eat++;
	sem_post(tmp->params->sem_eat_die);
	sem_post(tmp->params->sem_forks);
	// printf("\033[1;34m+++ give fork id%d\033[0m\n", tmp->id); // !
	sem_post(tmp->params->sem_forks);
	// printf("\033[1;34m+++ give fork id%d\033[0m\n", tmp->id); // !
}

void	sleeping_state(t_philo *tmp)
{
	tmp->state = SLEEPING;
	display_log(tmp->params, tmp, SLEEP);
	ft_wait_timer_ms(tmp->params->ms_to_sleep);
}

void	thinking_state(t_philo *tmp)
{
	tmp->state = THINKING;
	display_log(tmp->params, tmp, THINK);
}
