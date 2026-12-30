/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:00:00 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	ft_str_is_number(char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static long	ft_atol(char *str)
{
	long	result;
	int		i;

	result = 0;
	i = 0;
	while (str[i])
	{
		result = result * 10 + (str[i] - '0');
		if (result > 2147483647)
			return (-1);
		i++;
	}
	return (result);
}

static int	fill_rules(char **argv, t_rules *rules)
{
	rules->nb_coders = (int)ft_atol(argv[1]);
	rules->time_to_burnout = ft_atol(argv[2]);
	rules->time_to_compile = ft_atol(argv[3]);
	rules->time_to_debug = ft_atol(argv[4]);
	rules->time_to_refactor = ft_atol(argv[5]);
	rules->nb_compiles = (int)ft_atol(argv[6]);
	rules->dongle_cooldown = ft_atol(argv[7]);
	if (strcmp(argv[8], "fifo") == 0)
		rules->scheduler = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		rules->scheduler = EDF;
	else
		return (1);
	if (rules->nb_coders < 1 || rules->time_to_burnout < 0)
		return (1);
	if (rules->time_to_compile < 0 || rules->time_to_debug < 0)
		return (1);
	if (rules->time_to_refactor < 0 || rules->nb_compiles < 0)
		return (1);
	return (0);
}

int	parse_args(int argc, char **argv, t_rules *rules)
{
	int	i;

	if (argc != 9)
		return (1);
	i = 1;
	while (i <= 7)
	{
		if (!ft_str_is_number(argv[i]))
			return (1);
		i++;
	}
	return (fill_rules(argv, rules));
}
