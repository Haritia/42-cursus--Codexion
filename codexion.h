/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 23:20:15 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define FIFO 0
# define EDF 1

/*
** t_rules : les 8 informations du lancement
*/
typedef struct s_rules
{
	int		nb_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		nb_compiles;
	long	dongle_cooldown;
	int		scheduler;
}	t_rules;

/*
** t_data : donnees partagees entre tous les threads
**   dongles    = tableau de mutex (1 par dongle)
**   log_mutex  = protege printf contre les melanges
**   start_time = debut de la simulation
**   stop       = 1 quand on doit s'arreter
*/
typedef struct s_data
{
	t_rules			rules;
	pthread_mutex_t	*dongles;
	pthread_mutex_t	log_mutex;
	long			start_time;
	int				stop;
}	t_data;

/*
** t_coder : un codeur (un thread)
**   first / second = dongles dans l'ordre du verrouillage
**                    (le plus petit index d'abord, anti-deadlock)
*/
typedef struct s_coder
{
	int				id;
	int				compile_count;
	long			last_compile;
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;
	t_data			*data;
}	t_coder;

/* parsing.c */
int		parse_args(int argc, char **argv, t_rules *rules);

/* utils.c */
long	get_time_ms(void);
void	print_status(t_data *data, int id, char *msg);
void	ft_sleep(long ms);

/* init.c */
int		init_data(t_data *data, t_rules *rules);
t_coder	*init_coders(t_data *data);
void	cleanup(t_data *data, t_coder *coders);

/* coder.c */
void	*coder_routine(void *arg);
void	*coder_alone(void *arg);

#endif
