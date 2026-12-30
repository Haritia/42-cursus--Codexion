/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 23:20:15 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	run_simulation(t_data *data, t_coder *coders)
{
	pthread_t	*threads;
	int			i;

	threads = malloc(sizeof(pthread_t) * data->rules.nb_coders);
	if (!threads)
		return (1);
	data->start_time = get_time_ms();
	i = 0;
	while (i < data->rules.nb_coders)
	{
		coders[i].last_compile = data->start_time;
		if (data->rules.nb_coders == 1)
			pthread_create(&threads[i], NULL, coder_alone, &coders[i]);
		else
			pthread_create(&threads[i], NULL, coder_routine, &coders[i]);
		i++;
	}
	i = 0;
	while (i < data->rules.nb_coders)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	free(threads);
	return (0);
}

int	main(int argc, char **argv)
{
	t_rules	rules;
	t_data	data;
	t_coder	*coders;

	if (parse_args(argc, argv, &rules) != 0)
	{
		printf("Error\n");
		return (1);
	}
	if (init_data(&data, &rules) != 0)
		return (1);
	coders = init_coders(&data);
	if (!coders)
		return (1);
	run_simulation(&data, coders);
	cleanup(&data, coders);
	return (0);
}
