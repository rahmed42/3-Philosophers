/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/25 19:38:20 by rahmed           ###   ########.fr       */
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
	philo->params = params;
	if (philo && params && set_args(argc, argv, params))
		lunch_philo(params, philo);
	printf("END OF PHILO !!! --------\n"); //! test
	sem_unlink("PRINT");
	sem_unlink("GLOBAL");
	free_semaphores(philo, params);
	return (0);
}

void	lunch_philo(t_params *params, t_philo *philo)
{
	params->nb_philo_unrested = params->nb_of_philo;
	if (create_linked_philos(params, philo))
		return ;



	philo->pid = getpid();// ! test
	printf("~~~~~~~~~ TEST 1st PID = %d\n", philo->pid); //! test
	// TODO add fork + remove linked list join sem eat and die

	philo->pid = fork();
	printf("~~~~~~~~~ PID = %d\n", philo->pid); //! test





	if (create_threads(params, philo))
		return ;
	while (1)
		 if (!params->valid || !params->nb_philo_unrested)
		 	break ;
	if (params->nb_philo_unrested == 0)
		printf("\033[1;33m~~~ All philosophers rested ~~~\n\033[0m");
}

int	create_linked_philos(t_params *params, t_philo *philo)
{
	int			nb;
	t_philo		*tmp_philo;

	tmp_philo = philo;
	nb = 1;
	if (init_philo(params, philo, tmp_philo, nb))
		return (1);
	params->sem_forks = sem_open("FORK", O_CREAT, \
	S_IRUSR | S_IWUSR, params->nb_of_philo);
	params->sem_global = sem_open("GLOBAL", O_CREAT, \
	S_IRUSR | S_IWUSR, 1);
	params->sem_print = sem_open("PRINT", O_CREAT, \
	S_IRUSR | S_IWUSR, 1);
	return (0);
}
