#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000); // les deux en millisecondes
}

int	main(void)
{
	long	debut;

    debut = get_time_ms();
    long actuel = 0;
    while (get_time_ms() - debut < 10000)
    {
        while (get_time_ms() - actuel < 2000)
            usleep(500);
        printf("2 secondes ecoulees : %ld ms\n", get_time_ms() - debut);
        usleep(3000);
        actuel = get_time_ms();
    }

	// printf("debut : 0 ms\n %ld\n", debut);
	// usleep(500000);
	// printf("apres usleep : %ld ms\n", get_time_ms() - debut);
	return (0);
}
