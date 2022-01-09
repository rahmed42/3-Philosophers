/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   useful.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/08 14:12:17 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/09 14:59:42 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"



void	free_all(t_philo *philo, t_params *params)
{
	t_philo	*tmp;

	while (philo->id < params->nb_of_philo && params->valid)
	{
		tmp = philo->next;
		//pthread_mutex_destroy(&tmp->left_fork_mutex);
		//pthread_mutex_destroy(&tmp->right_fork_mutex);
		//pthread_mutex_destroy(&tmp->eat_mutex);
		free(philo);
		philo = tmp;
	}
	if (philo->id == params->nb_of_philo || !params->valid)
	{
		//pthread_mutex_destroy(&tmp->left_fork_mutex);
		//pthread_mutex_destroy(&tmp->right_fork_mutex);
		//pthread_mutex_destroy(&tmp->eat_mutex);
		free(philo);
		philo = NULL;
	}
	if (params)
		free(params);
}

int	atoi_lite(const char *str)
{
	size_t				i;
	unsigned long int	res;
	int					sign;

	i = 0;
	sign = 1;
	res = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i++] == '-')
			sign *= -1;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res *= 10;
		res += str[i++] - '0';
	}
	if (!((str[i] >= '0') && (str[i] <= '9')) && str[i] != '\0')
		return (0);
	return (res * sign);
}
