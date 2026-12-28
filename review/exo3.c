/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exo3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 16:05:24 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/28 16:55:21 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <stdio.h>


int ft_isdigit(char c)
{
	if (c >= '0' && c <= '9')
	    return (1);
	return (0);
}

int ft_isnumber(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}


long ft_stoi(char *str)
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

// int	main(int argc, char **argv)
// {
// 	int	i;
// 	int	j;

// 	if (argc != 9)
// 	{
// 		printf("Error");
// 		return (1);
// 	}
// 	i = 1;
// 	while (i < argc)
// 	{
// 		j = 0;
// 		while (argv[i][j])
// 		{
// 			if (argv[i][j] < '0' || argv[i][j] > '9')
// 			{
// 				printf("%s, Not a digit", argv[i]);
// 				return (1);
// 			}
// 			j++;
// 		}
// 		printf("argv[%d] = %s\n", i, argv[i]);
// 		i++;
// 	}
// 	return (0);
// }
void error_printer(int e)
{
	if (e == -1)
		printf("Error founded.");
}

int	main(int argc, char **argv)
{
	if (argc != 2)
		return (-1);
	if (ft_isnumber(argv[1]))
	    printf("%ld\n", ft_stoi(argv[1]));
	return (0);
}