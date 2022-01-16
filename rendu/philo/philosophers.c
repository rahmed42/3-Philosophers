/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/15 20:19:26 by rahmed           ###   ########.fr       */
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
	//exit(0); //!test
	//free_all(philo, params); // todo a verif si leaks
	//system ("leaks -q philo"); //! test
	return (0);
}

void	lunch_philo(t_philo *philo, t_params *params)
{
	//t_philo		*tmp;

	if (create_linked_philos(philo, params))
		return ;
	if (create_threads(philo, params))
		return ;
	while (params->valid) // todo a opti avec thread car Dies print plusieurs fois
	{
		/*
		philo = philo->next;
		if (philo->died == 1)
		{
			while (philo->next->valid)
			{
				philo->valid = 0;
				philo = philo->next;
			}
			params->valid = 0;

		}
		else if (philo->valid == 0)
		{
			tmp = philo;
			tmp = tmp->next;
			while (tmp != philo)
			{
				if (tmp->valid == 0)
				{
					tmp = tmp->next;
					if (tmp == philo)
						return ;
				}
			}

		}
		*/
	}
}

int	create_threads(t_philo *philo, t_params *params)
{
	pthread_t	*threads;
	pthread_t	*death;
	int			i;
	t_philo		*tmp;


	threads = (pthread_t *)malloc(sizeof(pthread_t) * params->nb_of_philo);
	death = (pthread_t *)malloc(sizeof(pthread_t) * params->nb_of_philo);
	if (!threads || !death)
		return (1);
	i = 0;
	tmp = philo;
	params->beginning_time = ft_get_time();
	while (i < params->nb_of_philo)
	{
		//printf("~~Philo id = %d - i = %d\n", tmp->id, i);// !test
		tmp->beginning_time = params->beginning_time;
		tmp->nb_times_each_eat = params->nb_times_each_eat;
		tmp->valid = params->valid;
		tmp->check_eat = params->check_eat;
		//usleep(1000);
		if (pthread_create(&threads[i], NULL, (void *)philo_thread, (void *)tmp))
		{
			free(threads);
			return (1);
		}
		//pthread_detach(threads[i]); //!test
		i++;
		tmp = tmp->next;

	}
	i = 0;
	while (i < params->nb_of_philo)
	{
		pthread_create(&death[i], NULL, (void *)dead_thread, philo);
		pthread_join(death[i], NULL);
	}
	////printf("THREAD JOIN %d \n", i);// !test
	//free(threads); //TODO Free at end
	return (0);
}

void	*dead_thread(void *arg)
{
	t_philo	*tmp;
	t_philo	*end;

	tmp = (t_philo *)arg;
	while (1)
	{
		if (tmp->died == 1)
		{
			//exit(0); //!test

			end = tmp;
		//	printf("\033[1;31m-----ONE DEAD------------------>id %d / dead ? %d\n", tmp->id, tmp->died);
			tmp = tmp->next;
			while (tmp != end)
			{
				tmp->died = 1;
				//pthread_mutex_lock(&tmp->left_fork_mutex);
				tmp->state = DIEING;
				//printf("----------------------->KILL id %d / end id : %d\n", tmp->id, end->id);
				tmp = tmp->next;
			}
			return (NULL);
		}
		tmp = tmp->next;
	}
	return (NULL);
}


void	*philo_thread(void *arg)
{
	t_philo		*tmp;

	tmp = (t_philo *)arg;
	if (tmp->id % 2 == 0)
		usleep(500);
//	else
//		usleep(2000);
	while (!tmp->died && tmp->valid)
	{
		if (tmp->check_eat && (tmp->nb_eat >= tmp->nb_times_each_eat))
		{
			tmp->valid = 0;
			printf("~~~~~~~~~~~~Philo %d finished after %d eats - valid = %d\n", tmp->id, tmp->nb_eat, tmp->valid); // ! TEST
			return (NULL);
		}
		else if (tmp->state == THINKING && !tmp->died)
		{
			tmp->state = EATING;
			tmp->end_time = ft_get_time();
			if (tmp->start_time == 0)
				tmp->start_time = tmp->end_time;
			tmp->elapsed_time = elapsed_ms(tmp->start_time, tmp->end_time);
			if (tmp->elapsed_time > tmp->ms_to_die)
			{
				//TODO : add a thread to check if died or not
				display_log(tmp, DIED);
				tmp->died = 1;
				return (NULL);
			}
			if (tmp->right_fork_mutex == &tmp->left_fork_mutex)
			{
				ft_wait_timer_ms(tmp->ms_to_die);
				display_log(tmp, DIED);
				tmp->died = 1;
				return (NULL);
			}
			pthread_mutex_lock(&tmp->left_fork_mutex);
			display_log(tmp, LFORK);
			pthread_mutex_lock(tmp->right_fork_mutex);
			display_log(tmp, RFORK);
			tmp->start_time = ft_get_time();
			display_log(tmp, EAT);
			ft_wait_timer_ms(tmp->ms_to_eat);
			tmp->nb_eat++;
			pthread_mutex_unlock(&tmp->left_fork_mutex);
			pthread_mutex_unlock(tmp->right_fork_mutex);
		}
		else if (tmp->state == EATING && !tmp->died)
		{
			tmp->state = SLEEPING;
			display_log(tmp, SLEEP);
			ft_wait_timer_ms(tmp->ms_to_sleep);
		}
		else if (tmp->state == SLEEPING && !tmp->died)
		{
			tmp->state = THINKING;
			display_log(tmp, THINK);
		}
		else if (tmp->state == DIEING)
		{
			printf("\033[1;31m   END    Philo %d died\n", tmp->id);
			return (NULL);
		}
	}
	return (NULL);
}

void display_log(t_philo *tmp, int err)
{
	pthread_mutex_lock(&tmp->print_mutex); //!Ne lock pas entre les threads
	if (err == DIED)
		printf("\033[1;31m%lldms ~ Philo %d : died (starved %dms overflow)\033[0m\n", ft_get_time() - tmp->beginning_time, tmp->id, tmp->elapsed_time - tmp->ms_to_die);
	if (tmp->died == 0)
	{
		if (err == LFORK)
			printf("\033[1;34m%lldms ~ Philo %d : has taken left fork\033[0m\n", ft_get_time() - tmp->beginning_time, tmp->id);
		if (err == 	RFORK)
			printf("\033[1;36m%lldms ~ Philo %d : has taken right fork\033[0m\n", ft_get_time() - tmp->beginning_time, tmp->id);
		if (err == EAT)
			printf("\033[1;32m%lldms ~ Philo %d : is eating\033[0m\n", ft_get_time() - tmp->beginning_time, tmp->id);
		if (err == SLEEP)
			printf("\033[1;35m%lldms ~ Philo %d : is sleeping\033[0m\n", ft_get_time() - tmp->beginning_time, tmp->id);
		if (err == THINK)
			printf("\033[1;33m%lldms ~ Philo %d : is thinking\033[0m\n", ft_get_time() - tmp->beginning_time, tmp->id);
	}
	pthread_mutex_unlock(&tmp->print_mutex);//!Ne lock pas entre les threads
}

int	create_linked_philos(t_philo *philo, t_params *params)
{
	int		nb;
	t_philo	*tmp;

	nb = 1;
	tmp = philo;
	while (nb <= params->nb_of_philo)
	{
		tmp->id = nb;
		tmp->state = THINKING;
		tmp->ms_to_die = params->ms_to_die;
		tmp->ms_to_eat = params->ms_to_eat;
		tmp->ms_to_sleep = params->ms_to_sleep;
		if (pthread_mutex_init(&tmp->left_fork_mutex, NULL) || \
		pthread_mutex_init(&tmp->print_mutex, NULL))
			return (1);
		if (nb < params->nb_of_philo)
		{
			tmp->next = (t_philo *)malloc(sizeof(t_philo));
			if (!tmp->next)
				return (1);
			memset(tmp->next, 0, sizeof(t_philo));
			tmp = tmp->next;
		}
		else
		{
			tmp->next = philo;
			tmp = philo;
		}
		++nb;
	}
	tmp = philo;
	nb = 1;
	while (nb <= params->nb_of_philo)
	{
		tmp->right_fork_mutex = &tmp->next->left_fork_mutex;
		//tmp->print_mutex = tmp->next->nxtprint_mutex;
		tmp = tmp->next;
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
		{
			params->nb_times_each_eat = atoi_lite(argv[5]);
			params->check_eat = params->nb_times_each_eat;
		}
	if ((params->nb_of_philo < 1 || params->ms_to_die <= 0 || \
	params->ms_to_eat <= 0 || params->ms_to_sleep <= 0) || \
	(params->check_eat && params->nb_times_each_eat <= 0))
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

