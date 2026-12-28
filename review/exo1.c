/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exo1.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 14:46:38 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/28 15:06:22 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	main(void)
{
	int		age;
	int		a;
	int		b;
	long	ms;

	a = 14;
	b = 12334;
	char *prenom; // rehefa string
	age = 12;
	prenom = "Tia";
	printf("My name is %s\nAge %d", prenom, age);
	printf("Leur somme: %d", a + b);
	ms = 95200000;
	printf("Un jour = %ld ms", ms);
}
