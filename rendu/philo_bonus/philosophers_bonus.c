/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/29 21:38:26 by rahmed           ###   ########.fr       */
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
	sem_unlink("/global");
	sem_unlink("/fork");
	if (philo && params && set_args(argc, argv, params))
	{
		create_philos(params, philo);
		launch_philo(params, philo);
	}
	// printf("END OF PHILO !!! --------\n"); //! test
	// sem_unlink("/print");
	// sem_unlink("/global");
	free_semaphores(philo, params);
	return (0);
}

void	create_philos(t_params *params, t_philo *philo)
{
	// params->nb_philo_unrested = params->nb_of_philo;
	philo->state = THINKING;
	philo->params = params;
	params->sem_forks = sem_open("/fork", O_CREAT | O_EXCL, \
	S_IRWXU | S_IRWXG | S_IRWXO, params->nb_of_philo);
	params->sem_global = sem_open("/global", O_CREAT | O_EXCL, \
	S_IRWXU | S_IRWXG | S_IRWXO, 0);
	params->sem_print = sem_open("/print", O_CREAT | O_EXCL, \
	S_IRWXU | S_IRWXG | S_IRWXO, 1);
}

void	launch_philo(t_params *params, t_philo *philo)
{
	int		i;
	pid_t	*pid;
//todo : add sem to eat and die  /// Mandatory add eat and die mutex protect
	i = 0;
	pid = malloc(sizeof(pid_t) * params->nb_of_philo); // ! to free
	params->top_time = ft_get_time();
	while (i < params->nb_of_philo)
	{
		if (i == (params->nb_of_philo / 2))
			usleep(params->ms_to_eat / 2);
		philo->id++;
		pid[i] = fork();
		if (pid[i] == -1)
			return ;
		if (pid[i] == 0)
		{
			if (create_threads(philo))
				return ;
			// printf("\033[1;35m~~~~~~Boot philo %d\033[0m\n", philo->id); // !
			philo_process(philo);
			// printf("\033[1;31m~~~~~~END philo %d\033[0m\n", philo->id); // !
			exit(0);
		}
		i++;
	}
	i = 0;
	sem_wait(params->sem_global);
	// printf("\033[1;31m~~~~SEM GLOBAL UNLOCKED\033[0m\n"); // !
	while (i < params->nb_of_philo)
	{
		if (waitpid(pid[i], NULL, WNOHANG) == 0)
			i++;
		else
			break ;
		if (i == params->nb_of_philo)
			i = 0;
	}
	// printf("\033[1;31m~~~~AFTER WAITPID\033[0m\n"); // !
}
