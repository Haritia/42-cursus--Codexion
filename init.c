/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:00:00 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_one_coder(t_coder *c, int i, t_data *data)
{
	int	left_id;
	int	right_id;

	c->id = i + 1;
	c->compile_count = 0;
	c->data = data;
	left_id = i;
	right_id = (i + 1) % data->rules.nb_coders;
	if (left_id < right_id)
	{
		c->first = &data->dongles[left_id];
		c->second = &data->dongles[right_id];
	}
	else
	{
		c->first = &data->dongles[right_id];
		c->second = &data->dongles[left_id];
	}
}

int	init_data(t_data *data, t_rules *rules)
{
	int	i;

	data->rules = *rules;
	data->stop = 0;
	if (pthread_mutex_init(&data->log_mutex, NULL) != 0)
		return (1);
	data->dongles = malloc(sizeof(pthread_mutex_t) * rules->nb_coders);
	if (!data->dongles)
		return (1);
	i = 0;
	while (i < rules->nb_coders)
	{
		if (pthread_mutex_init(&data->dongles[i], NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

t_coder	*init_coders(t_data *data)
{
	t_coder	*coders;
	int		i;

	coders = malloc(sizeof(t_coder) * data->rules.nb_coders);
	if (!coders)
		return (NULL);
	memset(coders, 0, sizeof(t_coder) * data->rules.nb_coders);
	i = 0;
	while (i < data->rules.nb_coders)
	{
		init_one_coder(&coders[i], i, data);
		i++;
	}
	return (coders);
}

void	cleanup(t_data *data, t_coder *coders)
{
	int	i;

	i = 0;
	while (i < data->rules.nb_coders)
	{
		pthread_mutex_destroy(&data->dongles[i]);
		i++;
	}
	pthread_mutex_destroy(&data->log_mutex);
	free(data->dongles);
	free(coders);
}
