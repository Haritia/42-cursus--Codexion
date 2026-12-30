/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 06:08:27 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 13:04:01 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <limits.h>
# include <string.h>
# include <pthread.h>

typedef enum s_scheduler
{
	FIFO,
	EDF
}   t_scheduler;

typedef struct s_arguments
{
    int		nb_coders;
    long	time_to_burnout;
    long	time_to_compile;
    long	time_to_debug;
    long	time_to_refactor;
    int		nb_compiles;
    long	dongle_cooldown;
    t_scheduler	scheduler;
}   t_arguments;


typedef struct s_coders
{
    int     ID;
    long    **add_dongle;
}   t_coders;

// All functions use in parsing.
int _isdigit(char c);
int _isnumber(char *str);
long _atol(char *str);
int _ispositive(int argc, char **argv);
int arg_parse(int argc, char **argv, t_arguments *args);

# endif
