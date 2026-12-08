/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haranivo <haranivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 23:20:15 by haranivo          #+#    #+#             */
/*   Updated: 2026/12/08 23:39:30 by haranivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <stdio.h>

int main(int argc, char **argv) {
    if (argc != 9)
        return 1;
    else {
        char number_of_coders = argv[1];
        char time_to_burnout = argv[2];
        char time_to_compile = argv[3];
        char time_to_debug = argv[4];
        char time_to_refactor = argv[5];
        char number_of_compiles_required = argv[6];
        char dongle_cooldown = argv[7];
        char scheduler = argv[8];
    }
}
