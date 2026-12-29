/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constants.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 14:59:10 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/29 15:51:04 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

typedef struct s_argumets
{
    long    number_of_coders;
    long    time_to_burnout;
    long    time_to_compile;
    long    time_to_debug;
    long    time_to_refactor;
    long    number_of_compiles_required;
    long    dongle_cooldown;
    t_enum  scheduler;
}           t_arguments;

typedef struct s_enum
{
    char    *FIFO;
    char    *EDF;
}           t_enum;

typedef struct s_coders
{
    int     ID;
    long    **add_dongle;
}           t_coders;
