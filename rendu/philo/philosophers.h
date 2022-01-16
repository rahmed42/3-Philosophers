/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/04 17:03:54 by rahmed            #+#    #+#             */
/*   Updated: 2022/01/16 17:32:43 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <string.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>

enum	e_state
{
	THINKING,
	EATING,
	SLEEPING,
	DIEING
};

enum	e_message
{
	DIED,
	LFORK,
	RFORK,
	EAT,
	SLEEP,
	THINK
};

typedef struct s_params
{
	int				nb_of_philo;
	int				ms_to_die;
	int				ms_to_eat;
	int				ms_to_sleep;
	int				nb_times_each_eat;
	int				nb_philo_unrested;
	int				valid;
	int				check_eat;
	long long		beginning_time;
	pthread_mutex_t	print_mutex;
	//t_philo			*philo;
}	t_params;

typedef struct s_philo
{
	int				id;
	int				state;
	int				died;
	int				start_time;
	int				end_time;
	int				elapsed_time;
	int  			finish_eating;
	//long long		beginning_time;

	//int				ms_to_die;
	//int				ms_to_eat;
	//int				ms_to_sleep;

	struct s_philo	*next;
	pthread_mutex_t	left_fork_mutex;
	pthread_mutex_t	*right_fork_mutex;
	//pthread_mutex_t	eat_mutex;

	//pthread_mutex_t	*nxtprint_mutex;
	int				nb_eat;


	//int				nb_times_each_eat;
	//int				valid;
	//int				check_eat;
	pthread_t		thread;
	t_params		*params;
}	t_philo;

/*philosophers.c*/
void		lunch_philo(t_params *params, t_philo *philo);
int			create_threads(t_params *params, t_philo *philo);
void		*dead_thread(void *arg);
void		*philo_thread(void *arg);
void		display_log(t_params *params, t_philo *philo, int err);
int			create_linked_philos(t_params *params, t_philo *philo);
int			set_args(int argc, char **argv, t_params	*params);
void		test_overtime(t_params	*params); //!test

/*useful.c*/
void		free_all(t_philo *philo, t_params *params);
int			atoi_lite(const char *str);

/*timing.c*/
long long	ft_get_time(void);
long long	elapsed_ms(long long start, long long end);
int			ft_wait_timer_ms(long timerms);

#endif
