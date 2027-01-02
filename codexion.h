/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 06:08:27 by haranivo          #+#    #+#             */
/*   Updated: 2027/01/02 14:28:47 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef enum s_scheduler
{
	FIFO,
	EDF
}					t_scheduler;

typedef struct s_arguments
{
	int				nb_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				nb_compiles;
	long			dongle_cooldown;
	t_scheduler		scheduler;
}					t_arguments;

typedef struct s_coder
{
	int				id;
	long long		start;
	pthread_mutex_t	dongle;
	t_arguments *args; // nisy etoile teto
}					t_coder;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	state;
}					t_dongle;

// All functions use in parsing.
int					_isdigit(char c);
int					_isnumber(char *str);
long				_atol(char *str);
int					_ispositive(int argc, char **argv);
int					arg_parse(int argc, char **argv, t_arguments *args);
long				get_time_ms(void);
void				*coder_init(t_arguments args);
void				free_stock(char **stock);
void				*coders(void *arg);

#endif