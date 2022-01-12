/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/12 18:06:03 by rahmed           ###   ########.fr       */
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
	system ("leaks -q philo"); //! test
	return (0);
}

void	lunch_philo(t_philo *philo, t_params *params)
{
	if (create_linked_philos(philo, params))
		return ;
	if (create_threads(philo, params))
		return ;
	while (!philo->died && params->valid);
}

int	create_threads(t_philo *philo, t_params *params)
{
	pthread_t	*threads;
	int			i;
	t_philo		*tmp;

	threads = (pthread_t *)malloc(sizeof(pthread_t) * params->nb_of_philo);
	if (!threads)
		return (1);
	i = 0;
	tmp = philo;
	while (i < params->nb_of_philo)
	{
		//printf("~~Philo id = %d - i = %d\n", tmp->id, i);// !test

		if (pthread_create(&threads[i], NULL, (void *)philo_thread, (void *)tmp))
			return (1);
		//printf("THREAD CREATED %d - ID %d\n", i, tmp->id);// !test
		//if (pthread_join(threads[i], NULL))
		//	return (1);
		//printf("THREAD JOIN %d \n", i);// !test
		//pthread_detach(threads[i]);
		i++;
		tmp = tmp->next;
	}
	//free(threads);
	return (0);
}

void	*philo_thread(t_philo *philo, t_params *params)
{

	(void)params;
	(void)philo;
	if (philo->id % 2 == 0)
		usleep(1000);

	/*
	philo->died = 1;
	pthread_mutex_lock(&philo->left_fork_mutex);
	int i = 0;
	while (i < 3)
	{
		usleep(100000);
		philo->nb_eat_mutex++;
		printf("eats = %d, philo ID = %d\n",philo->nb_eat_mutex,philo->id);
		i++;
	}
	philo->died = 1;
	params->valid = 0;
	pthread_mutex_unlock(&philo->left_fork_mutex);
*/


	while (!philo->died)// && params->valid)
	{
/*
		if (params->check_eat && (philo->nb_eat_mutex >= params->nb_times_each_eat))
		{
			params->valid = 0;
			printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~Philo %d finished after %d eats - valid = %d\n", philo->id, philo->nb_eat_mutex, params->valid); // ! TEST
			break;
		}
*/

		if (philo->state == THINKING)
		{
			philo->state = EATING;

			philo->end_time = ft_get_time();
			if (philo->start_time == 0)
				philo->start_time = philo->end_time;
			philo->elapsed_time = elapsed_ms(philo->start_time, philo->end_time);

			pthread_mutex_lock(&philo->left_fork_mutex);
			printf("%lldms - Philo %d : has taken left fork\n", ft_get_time(), philo->id);
			pthread_mutex_lock(philo->right_fork_mutex);
			printf("%lldms - Philo %d : has taken right fork\n", ft_get_time(), philo->id);
			pthread_mutex_lock(&philo->nb_eat_mutex);

			printf(">>>>>>>>>>>>>>>>>>>>Philo %d starved while %d/%dms\n", philo->id, philo->elapsed_time, philo->ms_to_die); // ! TEST

			if (philo->elapsed_time > philo->ms_to_die)
			{
				philo->died = 1;
				//params->valid = 0;
				printf("%lldms - Philo %d : died\n", ft_get_time(), philo->id);
				//printf("Number of eats = %d\n", philo->nb_eat_mutex);

				exit (0); // ! INTERDIT
				//return (NULL);
			}

			philo->start_time = ft_get_time();
			printf("%lldms - Philo %d : is eating\n", ft_get_time(), philo->id);
			ft_wait_timer_ms(philo->ms_to_eat);
			//philo->nb_eat_mutex++;
			pthread_mutex_unlock(&philo->nb_eat_mutex);
			pthread_mutex_unlock(&philo->left_fork_mutex);
			pthread_mutex_unlock(philo->right_fork_mutex);

		}
		else if (philo->state == EATING)
		{
			philo->state = SLEEPING;
			printf("%lldms - Philo %d : is sleeping\n", ft_get_time(), philo->id);
			ft_wait_timer_ms(philo->ms_to_sleep);
		}

		else if (philo->state == SLEEPING)
		{
			philo->state = THINKING;
			printf("%lldms - Philo %d : is thinking\n", ft_get_time(), philo->id);
		}

	}

	return (NULL);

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
		//tmp->left_fork_mutex = nb;
		//tmp->right_fork_mutex = (nb + 1) % params->nb_of_philo;
		tmp->ms_to_die = params->ms_to_die;
		tmp->ms_to_eat = params->ms_to_eat;
		tmp->ms_to_sleep = params->ms_to_sleep;
		if (pthread_mutex_init(&tmp->left_fork_mutex, NULL) || \
		pthread_mutex_init(&tmp->nb_eat_mutex, NULL))
		//pthread_mutex_init(tmp->right_fork_mutex, NULL)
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
		////printf("~~tmp id = %d- nb = %d\n", tmp->id, nb);// !test
		++nb;
	}
	// TODO Create right fork link FCT
	tmp = philo;
	nb = 1;
	while (nb <= params->nb_of_philo)
	{
		tmp->right_fork_mutex = &tmp->next->left_fork_mutex;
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
			params->check_eat = 1;
		}
	if ((params->nb_of_philo < 2 || params->ms_to_die <= 0 || \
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

