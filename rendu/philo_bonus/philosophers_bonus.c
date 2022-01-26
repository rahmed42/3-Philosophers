/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/27 00:48:51 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	main(int argc, char **argv)
{
	t_philo		*philo;
	t_params	*params;

	params = (t_params *)malloc(sizeof(t_params));
	memset(params, 0, sizeof(t_params));
	philo = (t_philo *)malloc(sizeof(t_philo));
	memset(philo, 0, sizeof(t_philo));
	sem_unlink("/print");
	// sem_unlink("/global");
	sem_unlink("/fork");
	if (philo && params && set_args(argc, argv, params))
	{
		create_philos(params, philo);
		lunch_philo(params, philo);
	}
	//printf("END OF PHILO !!! --------\n"); //! test
	sem_unlink("/print");
	// sem_unlink("/global");
	free_semaphores(philo, params);
	return (0);
}

void	create_philos(t_params *params, t_philo *philo)
{
	params->nb_philo_unrested = params->nb_of_philo;
	philo->state = THINKING;
	philo->params = params;
	philo->pid = 1;
	params->sem_forks = sem_open("/fork", O_CREAT | O_EXCL, \
	S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, params->nb_of_philo);
	// params->sem_global = sem_open("/global", O_CREAT | O_EXCL, \
	// S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, 1);
	params->sem_print = sem_open("/print", O_CREAT | O_EXCL, \
	S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH, 1);
}

void	lunch_philo(t_params *params, t_philo *philo)
{
	int	i;

	i = 0;
	// TODO add /fork - join sem eat and die
	params->top_time = ft_get_time();
	while (i++ < params->nb_of_philo)
	{
		if (philo->pid != 0)
		{
			// if (philo->id > params->nb_of_philo / 2)
				// usleep(2000);
			philo->id++;
			philo->pid = fork();

		}
	}
	if (philo->pid == 0) //child
	{
		// printf("----------------CREATE CHILD ID = %d\n", philo->id); //! test
		if (create_threads(philo))
			return ;
		philo_process(philo);
		// printf("<<<<<<<<<<<EXITED CHILD ID = %d\n", philo->id); //! test
		exit(0);
	}
	else // parent
	{
		waitpid(philo->pid, NULL, 0);
		// printf("*********EXITED PARENT PID = %d\n", philo->pid); //! test
	}
	if (params->nb_philo_unrested == 0) // non decomptes par les process child
		printf("\033[1;33m~~~ All philosophers rested ~~~\n\033[0m");
}
