/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/08 21:54:55 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	main(int argc, char **argv)
{
	t_philo		*philo;
	t_params	*params;

	philo = (t_philo *)malloc(sizeof(t_philo));
	memset(philo, 0, sizeof(t_philo));
//printf("Create philo struct at %p -> %p\n", philo, philo->next);//!test
	params = (t_params *)malloc(sizeof(t_params));
	memset(params, 0, sizeof(t_params));
	if (philo && params && set_args(argc, argv, params))
		lunch_philo(philo, params);
	free_all(philo, params);
	//system ("leaks -q philo");
	return (0);
}

void	lunch_philo(t_philo *philo, t_params *params)
{
	if (create_linked_philos(philo, params))
		return ;
	while (1);
}

void	*routine(t_philo *philo, t_params *params)
{
	//while (philo->nb_eats < params->nb_times_each_eat)
	//{
		//todo : timestamp_in_ms ID ACTION
		pthread_mutex_lock(&philo->left_fork_mutex);
		pthread_mutex_lock(&philo->right_fork_mutex);
		printf("Philosopher %d has taken a fork\n", philo->id);//!test
		pthread_mutex_lock(&philo->eat_mutex);
		printf("Philosopher %d is eating\n", philo->id);//!test
		ft_wait_timer_ms(params->ms_to_eat);
		philo->nb_eats++;
		pthread_mutex_unlock(&philo->eat_mutex);
		philo->state = THINKING;
		printf("Philosopher %d is thinking\n", philo->id);//!test
		ft_wait_timer_ms(params->ms_to_sleep);
		philo->state = SLEEPING;
		printf("Philosopher %d is sleeping\n", philo->id);//!test
//	}
//	philo->died = 1;
	return (NULL);
}

int	create_linked_philos(t_philo *philo, t_params *params)
{
	int		nb;
	t_philo	*begin;

	nb = 1;
	begin = philo;
	while (nb <= params->nb_of_philo)
	{
		philo->id = nb;
		philo->state = THINKING;
		philo->left_fork = nb;
		philo->right_fork = (nb + 1) % params->nb_of_philo;
		if (pthread_mutex_init(&philo->left_fork_mutex, NULL) || \
		pthread_mutex_init(&philo->right_fork_mutex, NULL) || \
		pthread_mutex_init(&philo->eat_mutex, NULL))
			return (1);
		pthread_create(&philo->thread, NULL, routine(philo, params), philo);
		if (nb == params->nb_of_philo)
			philo->next = begin;
		else
		{
			philo->next = (t_philo *)malloc(sizeof(t_philo));
			if (!philo->next)
				return (1);
			memset(philo->next, 0, sizeof(t_philo));
			philo = philo->next;
		}
		++nb;
	}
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
		params->nb_times_each_eat = atoi_lite(argv[5]);
	if ((params->nb_of_philo < 2 || params->ms_to_die <= 0 || \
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

//printf("VALUES : ./philo <nb_of_philosophers&forks %d> <ms_to_die %d> " \
//	"<ms_to_eat %d> <ms_to_sleep %d> <[nb_times_each_philosopher_must_eat %d]>\n",	\
//	params->nb_of_philo, params->ms_to_die, params->ms_to_eat, params->ms_to_sleep, params->nb_times_each_eat); // !test


void	test_overtime(t_params	*params) //!test
{
	(void)params;
	long long	start;
	int			delta;
	int			tabcount[10000];
	int			i;
	int seuil_err;

	long ms = 10;
	seuil_err = ms + 2;
	int nberr = 10;
	i = 0;
	int test = 0;
	while (1)
	{
		test++;
		start = ft_get_time();
		ft_wait_timer_ms(ms);
		delta = ft_get_time() - start;
		if (delta > seuil_err)
			tabcount[i++] = delta;
		if (i == nberr)
		{
			while (i)
			{
				printf("tabcount[%d] = %d ms\n", nberr - i, tabcount[nberr - i]);
				i--;
			}
			printf("test = %d\n", test);
			i = 0;
			//break;//!test
		}
	}
}

