/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:05:22 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/05 19:24:02 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	ft_usclock(void)
{
	//struct timeval	start;
	//struct timeval	end;
	int				start_time;
	int				end_time;

	//gettimeofday(&start, NULL);
	//start_time = start.tv_sec;
	printf("start: %d usec\n", start_time);
	usleep(100000);
	//gettimeofday(&end, NULL);
	//end_time = end.tv_sec;
	printf("end  : %d usec\n", end_time);
	printf("time: %d sec\n", end_time - start_time);
}

int	main(int argc, char **argv)
{
	(void) argc;
	(void) argv;
	ft_usclock();
	return (0);
}
