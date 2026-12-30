/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 06:11:14 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 20:42:57 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	_isdigit(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	_isnumber(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

long	_atol(char *str)
{
	long	nbr;
	int		i;

	nbr = 0;
	i = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		nbr = nbr * 10 + (str[i] - '0');
		i++;
	}
	return (nbr);
}

int	_ispositive(int argc, char **argv)
{
	int	i;
	int	num;

	i = 1;
	while (i < argc - 1)
	{
		if (_isnumber(argv[i]) == 0)
		{
			printf("Error: Invalid number format: %s\n", argv[i]);
			return (1);
		}
		num = atoi(argv[i]);
		if (num < 0 || atoi(argv[1]) == 0)
		{
			printf("Error: Invalid number: %s in argv[%d]\n", argv[i], i);
			return (1);
		}
		i++;
	}
	return (0);
}

int	arg_parse(int argc, char **argv, t_arguments *args)
{
	if (argc != 9)
	{
		printf("Usage: %s <number_of_coders><time_to_burnout><time_to_compile><time_to_debug><time_to_refactor><number_of_compiles_required><dongle_cooldown><scheduler>\n ",
				argv[0]);
		return (1);
	}
	if (_ispositive(argc, argv) != 0)
		return (-1);
	args->nb_coders = atoi(argv[1]);
	args->time_to_burnout = _atol(argv[2]);
	args->time_to_compile = _atol(argv[3]);
	args->time_to_debug = _atol(argv[4]);
	args->time_to_refactor = _atol(argv[5]);
	args->nb_compiles = atoi(argv[6]);
	args->dongle_cooldown = _atol(argv[7]);
	if (strcmp(argv[8], "fifo") == 0)
		args->scheduler = FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		args->scheduler = EDF;
	else
	{
		printf("Error: Unknown scheduler '%s' in arguments\n", argv[8]);
		return (-1);
	}
	return (0);
}

// int	main(int argc, char **argv)
// {
// 	t_arguments rules;

// 	if (arg_parse(argc, argv, &rules) != 0)
// 		return (1);
// 	printf("nb_coders = %d\n", rules.nb_coders);
// 	printf("time_to_burnout = %ld\n", rules.time_to_burnout);
// 	printf("time_to_compile = %ld\n", rules.time_to_compile);
// 	printf("time_to_debug = %ld\n", rules.time_to_debug);
// 	printf("time_to_refactor = %ld\n", rules.time_to_refactor);
// 	printf("nb_compiles = %d\n", rules.nb_compiles);
// 	printf("dongle_cooldown = %ld\n", rules.dongle_cooldown);
// 	printf("scheduler = %i\n", rules.scheduler);
// 	return (0);
// }