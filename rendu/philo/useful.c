/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   useful.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/08 14:12:17 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/18 16:44:37 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	free_all(t_philo *philo, t_params *params)
{
	t_philo	*nxt;
	int		i;

	i = 0;
	nxt = philo;
	if (philo)
	{
		while ((i < params->nb_of_philo) && nxt)
		{
			pthread_mutex_destroy(&nxt->left_fork_mutex);
			if (i < params->nb_of_philo - 1)
				nxt = nxt->next;
			i++;
		}
		free(philo);
	}
	if (params)
	{
		pthread_mutex_destroy(&params->print_mutex);
		pthread_mutex_destroy(&params->global_mutex);
		free(params);
	}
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
