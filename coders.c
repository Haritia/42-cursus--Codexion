/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 15:41:46 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/31 10:19:27 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	*coder_create(t_arguments args)
{
	t_coder	*coders;
	int		i;

	i = 0;
	while (i < args.nb_coders)
	{
		coders[i].id = i + 1;
		coders[i].args = &args;
		i++;
	}
	coders = malloc(sizeof(t_coder) * args.nb_coders);
	if (!coders)
		return (-1);
	memset(coders, 0, sizeof(t_coder) * args.nb_coders);
	return (coders);
}

void	free_stock(char **stock)
{
	free(*stock);
	*stock = NULL;
}

void	*coders(void *arg)
{
	t_coder	*coder;
	long	start;

	coder = (t_coder *)arg;
	start = get_time_ms();
	pthread_mutex_lock(&coder->dongle);
	printf("%ld %d has taken a dongle\n", get_time_ms() - start, coder->id);
	while (get_time_ms() - start < coder->args->time_to_burnout)
		usleep(500);
	printf("%ld %d burned out\n", get_time_ms() - start, coder->id);
	pthread_mutex_unlock(&coder->dongle);
	return (NULL);
}

// int	main(int argc, char **argv)
// {
// 	pthread_t		thread;
// 	t_coder			coder;
// 	t_arguments		rules;

// 	if (arg_parse(argc, argv, &rules) != 0)
// 		return (1);
// 	coder.id = 1;
// 	coder.args = &rules;
// 	if (pthread_mutex_init(&coder.dongle, NULL) != 0)
// 		return (1);
// 	if (pthread_create(&thread, NULL, coders, &coder) != 0)
// 	{
// 		pthread_mutex_destroy(&coder.dongle);
// 		return (1);
// 	}
// 	pthread_join(thread, NULL);
// 	pthread_mutex_destroy(&coder.dongle);
// 	return (0);
// }
