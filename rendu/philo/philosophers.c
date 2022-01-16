/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/16 19:32:13 by rahmed           ###   ########.fr       */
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
//printf("Create philo struct at \nparams %p\nphilo0 %p\n", params, philo);//!test
	if (philo && params && set_args(argc, argv, params))
		lunch_philo(params, philo);
	//exit(0); //!test
	//free_all(philo, params); // todo a verif si leaks
	//system ("leaks -q philo"); //! test
	return (0);
}

void	lunch_philo(t_params *params, t_philo *philo)
{
	params->nb_philo_unrested = params->nb_of_philo;
	if (create_linked_philos(params, philo))
		return ;
	if (create_threads(params, philo))
		return ;
	while (params->valid && params->nb_philo_unrested) // todo a opti avec thread car Dies print plusieurs fois
	{
		/*
		nb_philo_unrested = params->nb_of_philo;
		if (tmp->finish_eating == 1)
		{
			started_philo = tmp;

			while (tmp->finish_eating == 1 && started_philo != params->philo)
			{
				printf("Philosopher %d/%d is rested\n", tmp->id, nb_philo_unrested);
				--nb_philo_unrested;
				tmp = tmp->next;
			}
			//if (started_philo == params->philo)
			//	break ;
		}
		else
			tmp = tmp->next;
		*/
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

int	create_linked_philos(t_params *params, t_philo *philo)
{
	int			nb;
	//t_params	*tmp_params;
	t_philo		*tmp_philo;

	//tmp_params = params;
	tmp_philo = philo;
	nb = 1;
	//tmp->philo = params->philo;
	while (nb <= params->nb_of_philo)
	{
		tmp_philo->id = nb;
		tmp_philo->state = THINKING;
		tmp_philo->params = params;
		if (pthread_mutex_init(&tmp_philo->left_fork_mutex, NULL) || \
		pthread_mutex_init(&params->print_mutex, NULL))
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
		//printf("Next philo struct at \n>>params %p\nphilo%d %p  -> %p\n", params, nb, tmp_philo, tmp_philo->next);//!test
		tmp_philo->right_fork_mutex = &tmp_philo->next->left_fork_mutex;
		//tmp->print_mutex = tmp->next->nxtprint_mutex;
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
	params->beginning_time = ft_get_time();
	while (i < params->nb_of_philo)
	{
		if (pthread_create(&(tmp_philo->thread), NULL, (void *)&philo_thread, (void *)tmp_philo))
		{
			printf("Error creating thread\n");//!test
			return (1);
		}
		usleep(500);
		tmp_philo = tmp_philo->next;
		++i;
	}
	return (0);
}

void	*philo_thread(void *arg)
{
	t_philo		*tmp;
	long long	elapsed;

	tmp = (t_philo *)arg;
	if (tmp->id % 2 == 0)
		usleep(1000);
	while (!tmp->died && tmp->params->valid && !tmp->finish_eating)
	{
		if (tmp->start_time == 0)
			tmp->start_time = ft_get_time();
		elapsed = elapsed_ms(tmp->start_time, ft_get_time());
		if (elapsed > tmp->params->ms_to_die)
		{
			tmp->elapsed_time = elapsed;
			tmp->died = 1;
			display_log(tmp->params, tmp, DIED);
			tmp->params->valid = 0;
			return (NULL);
		}
		if (tmp->params->check_eat && (tmp->nb_eat >= tmp->params->nb_times_each_eat))
		{
			--tmp->params->nb_philo_unrested;
			tmp->finish_eating = 1;
			printf("~~~~~~~~~~~~Philo %d finished after %d eats - valid = %d\n", tmp->id, tmp->nb_eat, tmp->params->valid); // ! TEST
			return (NULL);
		}
		else if (tmp->state == THINKING && !tmp->died && tmp->params->valid)
		{
			tmp->state = EATING;
			tmp->end_time = ft_get_time();
			tmp->elapsed_time = elapsed_ms(tmp->start_time, tmp->end_time);
			if (tmp->elapsed_time > tmp->params->ms_to_die)
			{
				tmp->died = 1;
				display_log(tmp->params, tmp, DIED);
				tmp->params->valid = 0;
				return (NULL);
			}
			if (tmp->right_fork_mutex == &tmp->left_fork_mutex)
			{
				ft_wait_timer_ms(tmp->params->ms_to_die, tmp);
				tmp->died = 1;
				display_log(tmp->params, tmp, DIED);
				tmp->params->valid = 0;
				return (NULL);
			}
			pthread_mutex_lock(&tmp->left_fork_mutex);
			display_log(tmp->params, tmp, LFORK);
			pthread_mutex_lock(tmp->right_fork_mutex);
			display_log(tmp->params, tmp, RFORK);
			tmp->start_time = ft_get_time();
			display_log(tmp->params, tmp, EAT);
			ft_wait_timer_ms(tmp->params->ms_to_eat, tmp);
			tmp->nb_eat++;
			pthread_mutex_unlock(&tmp->left_fork_mutex);
			pthread_mutex_unlock(tmp->right_fork_mutex);
		}
		else if (tmp->state == EATING && !tmp->died && tmp->params->valid)
		{
			tmp->state = SLEEPING;
			display_log(tmp->params, tmp, SLEEP);
			ft_wait_timer_ms(tmp->params->ms_to_sleep, tmp);
		}
		else if (tmp->state == SLEEPING && !tmp->died && tmp->params->valid)
		{
			tmp->state = THINKING;
			display_log(tmp->params, tmp, THINK);
		}
		else if (tmp->state == DIEING || tmp->died)
		{
			printf("\033[1;31m   END    Philo %d died\n", tmp->id);
			return (NULL);
		}
	}
	return (NULL);

}

void display_log(t_params *params, t_philo *philo, int err)
{
	t_philo		*tmp;

	tmp = philo;
	pthread_mutex_lock(&params->print_mutex); //!Ne lock pas entre les threads
	if (params->valid)
	{
		if (err == DIED)
			printf("\033[0;41m%lldms ~ Philo %d : died ~starved %dms overflow~\033[0m\n", ft_get_time() - params->beginning_time, philo->id, philo->elapsed_time - params->ms_to_die);
		if (err == LFORK)
			printf("\033[1;34m%lldms ~ Philo %d : has taken left fork\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == 	RFORK)
			printf("\033[0;36m%lldms ~ Philo %d : has taken right fork\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == EAT)
			printf("\033[1;32m%lldms ~ Philo %d : is eating\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == SLEEP)
			printf("\033[0;35m%lldms ~ Philo %d : is sleeping\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
		if (err == THINK)
			printf("\033[0;33m%lldms ~ Philo %d : is thinking\033[0m\n", ft_get_time() - params->beginning_time, philo->id);
	}
	pthread_mutex_unlock(&params->print_mutex);//!Ne lock pas entre les threads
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
