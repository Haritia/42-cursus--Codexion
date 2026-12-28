/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 23:20:15 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/28 15:21:33 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	main(int argc, char **argv)
{
	char	number_of_coders;
	char	time_to_burnout;
	char	time_to_compile;
	char	time_to_debug;
	char	time_to_refactor;
	char	number_of_compiles_required;
	char	dongle_cooldown;
	char	scheduler;

	if (argc != 9)
		return (1);
	else
	{
		number_of_coders = argv[1];
		time_to_burnout = argv[2];
		time_to_compile = argv[3];
		time_to_debug = argv[4];
		time_to_refactor = argv[5];
		number_of_compiles_required = argv[6];
		dongle_cooldown = argv[7];
		scheduler = argv[8];
	}
	printf("number of coder = %d\ntime to burnout = %d\ntime to compile =
				% d\ntime to debug = % d\ntime to refactor =
					% d\nnumber of compile = % d\ndongle cooldown =
					% d\nscheduler = %
				s ", number_of_coders,
				time_to_burnout,
			time_to_compile,
			time_to_debug,
			time_to_refactor,
			number_of_compiles_required,
			dongle_cooldown,
			scheduler)
}
++