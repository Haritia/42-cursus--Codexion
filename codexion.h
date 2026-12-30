/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 06:08:27 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 07:01:46 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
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

/* 2. Les prototypes de tes fonctions */
void	*routine(void *arg);

#endif
