/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 12:00:00 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/30 12:00:00 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	do_cycle(t_coder *c)
{
	pthread_mutex_lock(c->first);
	print_status(c->data, c->id, "has taken a dongle");
	pthread_mutex_lock(c->second);
	print_status(c->data, c->id, "has taken a dongle");
	print_status(c->data, c->id, "is compiling");
	c->last_compile = get_time_ms();
	ft_sleep(c->data->rules.time_to_compile);
	pthread_mutex_unlock(c->first);
	pthread_mutex_unlock(c->second);
	print_status(c->data, c->id, "is debugging");
	ft_sleep(c->data->rules.time_to_debug);
	print_status(c->data, c->id, "is refactoring");
	ft_sleep(c->data->rules.time_to_refactor);
}

void	*coder_routine(void *arg)
{
	t_coder	*c;
	int		i;

	c = (t_coder *)arg;
	i = 0;
	while (i < c->data->rules.nb_compiles)
	{
		do_cycle(c);
		c->compile_count++;
		i++;
	}
	return (NULL);
}

void	*coder_alone(void *arg)
{
	t_coder	*c;

	c = (t_coder *)arg;
	pthread_mutex_lock(c->first);
	print_status(c->data, c->id, "has taken a dongle");
	while (get_time_ms() - c->last_compile < c->data->rules.time_to_burnout)
		usleep(500);
	print_status(c->data, c->id, "burned out");
	pthread_mutex_unlock(c->first);
	return (NULL);
}
