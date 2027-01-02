/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/02 13:21:21 by haranivo          #+#    #+#             */
/*   Updated: 2027/01/02 14:31:06 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*dongle_create(int n)
{
	pthread_mutex_t	*dongles;
	int				i;

	dongles = malloc(sizeof(pthread_mutex_t) * n);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < n)
	{
		pthread_mutex_init(&dongles[i], NULL);
		i++;
	}
	return (dongles);
}

void	dongle_destroy(pthread_mutex_t *dongles, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&dongles[i]);
		i++;
	}
	free(dongles);
}

int	main(int argc, char **argv)
{
	pthread_mutex_t	*dongles;
	int				n;

	if (argc != 2)
	{
		printf("usage: %s <nbr>\n", argv[0]);
		return (1);
	}
	n = atoi(argv[1]);
	dongles = dongle_create(n);
	printf("Created %d dongles\n", n);
	if (!pthread_mutex_lock(&dongles[1]))
		printf("Tia lock the dongle 1\n");
	else if (!pthread_mutex_lock(&dongles[1]))
		printf("Hari lock the dongle 1\n");
	else
		pthread_mutex_unlock(&dongles[1]);
	return (0);
}

void	dongle_distribute(t_arguments args, int n)
{
	pthread_mutex_t *dongles;
	t_coder *coders;
	int left;
	int right;

	dongles = dongle_create(n);
	coders = coder_init(args);
	//while pour distribe le dongle au coder selon indexation circulare
}