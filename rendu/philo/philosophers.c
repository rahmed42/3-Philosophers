/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/19 19:47:48 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	main(int argc, char **argv)
{
	t_philo		*philo;
	t_params	*params;

	params = (t_params *)malloc(sizeof(t_params));
	memset(params, 0, sizeof(t_params));
	philo = (t_philo *)malloc(sizeof(t_philo));
	memset(philo, 0, sizeof(t_philo));
	philo->params = params;
	if (philo && params && set_args(argc, argv, params))
		lunch_philo(params, philo);
	//free_all(philo, params);
	//system ("leaks -q philo"); //! test
	return (0);
}

int	set_args(int argc, char **argv, t_params	*params)
{
	if (argc != 5 && argc != 6)
	{
		printf("ARG Error : ./philo <nb_of_philosophers&forks> <ms_to_die> " \
		"<ms_to_eat> <ms_to_sleep> <[nb_times_each_philosopher_must_eat]>\n");
		return (0);
	}
	params->nb_of_philo = atoi_lite(argv[1]);
	params->ms_to_die = atoi_lite(argv[2]);
	params->ms_to_eat = atoi_lite(argv[3]);
	params->ms_to_sleep = atoi_lite(argv[4]);
	if (argv[5])
	{
		params->nb_times_each_eat = atoi_lite(argv[5]);
		params->check_eat = 1;
	}
	if ((params->nb_of_philo < 1 || params->ms_to_die <= 0 || \
	params->ms_to_eat <= 0 || params->ms_to_sleep <= 0) || \
	(argc == 6 && params->nb_times_each_eat <= 0))
	{
		printf("ARG Error : ./philo <nb_of_philosophers&forks> <ms_to_die> " \
		"<ms_to_eat> <ms_to_sleep> <[nb_times_each_philosopher_must_eat]>\n");
		return (0);
	}
	else
		params->valid = 1;
	return (1);
}

void	lunch_philo(t_params *params, t_philo *philo)
{
	params->nb_philo_unrested = params->nb_of_philo;
	if (create_linked_philos(params, philo))
		return ;
	if (create_threads(params, philo))
		return ;
	while (1)
		if (!params->valid || !params->nb_philo_unrested)
			break ;
	if (params->nb_philo_unrested == 0)
		printf("\033[1;33m~~~ All philosophers rested ~~~\n\033[0m"); // !test
}

int	create_linked_philos(t_params *params, t_philo *philo)
{
	int			nb;
	t_philo		*tmp_philo;

	tmp_philo = philo;
	nb = 1;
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
	tmp_philo = philo;
	nb = 1;
	while (nb <= params->nb_of_philo)
	{
		tmp_philo->right_fork_mutex = &tmp_philo->next->left_fork_mutex;
		tmp_philo = tmp_philo->next;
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
	////params->beginning_time = ft_get_time();
	while (i < params->nb_of_philo)
	{
		if (pthread_create(&(tmp_philo->thread), NULL, (void *)&philo_thread, (void *)tmp_philo))
			return (1);
		////tmp_philo->start_time = params->beginning_time; //!test
		//if (pthread_create(&(tmp_philo->death), NULL, (void *)&death_thread, (void *)tmp_philo))
		//	return (1);
		//usleep(1000);
		tmp_philo = tmp_philo->next;
		++i;
	}
	if (pthread_create(&(tmp_philo->death), NULL, (void *)&death_thread, (void *)philo))
		return (1);
	params->beginning_time = ft_get_time();
	params->begin = 1;
	return (0);
}

void	*death_thread(void *arg)
{
	t_philo		*tmp;
	long long	elapsed;

	tmp = (t_philo *)arg;
	while (1)
	{
		if (tmp->params->begin)
		{
			if (tmp->id % 2 == 0)
				usleep(1000);
			if (tmp->params->nb_philo_unrested == 0)
				return (NULL);
			if (tmp->start_time == 0)
				tmp->start_time = tmp->params->beginning_time;
			elapsed	= elapsed_ms(tmp->start_time, ft_get_time());
			if (elapsed > tmp->params->ms_to_die)
			{
				//printf("elapsed ID %d : %lld\n", tmp->id, elapsed); //!test
				pthread_mutex_lock(&tmp->params->global_mutex);
				tmp->elapsed_time = elapsed;
				pthread_mutex_unlock(&tmp->params->global_mutex);
				display_log(tmp->params, tmp, DIED);
				return (NULL);
			}
			tmp = tmp->next;
		}
		//usleep(100);
	}
	return (NULL);
}

void	*philo_thread(void *arg)
{
	t_philo		*tmp;
	// long long	elapsed;

	tmp = (t_philo *)arg;
	//if (tmp->params->begin)
	{
		while (tmp->start_time == 0);
		if (tmp->id % 2 == 0)
			usleep(1000);
		//else
		//	usleep(500);
		while (!tmp->died && tmp->params->valid && !tmp->finish_eating)
		{
			if (tmp->params->check_eat && (tmp->nb_eat >= tmp->params->nb_times_each_eat))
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
	}
	return (NULL);
}
