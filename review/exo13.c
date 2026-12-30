#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

typedef struct s_data
{
	int				id;
	pthread_mutex_t	*verrou;
}	t_data;

void	*routine(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	pthread_mutex_lock(data->verrou);
	printf("Thread %d : j'ai le verrou\n", data->id);
	usleep(500000);
	printf("Thread %d : je le rends\n", data->id);
	pthread_mutex_unlock(data->verrou);
	return (NULL);
}

int	main(void)
{
	pthread_t		fil1;
	pthread_t		fil2;
	pthread_t		fil3;
	pthread_mutex_t	verrou;
	t_data			d1;
	t_data			d2;
    t_data          d3;

	pthread_mutex_init(&verrou, NULL);
	d1.id = 1;
	d1.verrou = &verrou;
	d2.id = 2;
	d2.verrou = &verrou;
    d3.id = 3;
    d3.verrou = &verrou;
	pthread_create(&fil1, NULL, routine, &d1);
	pthread_create(&fil2, NULL, routine, &d2);
	pthread_create(&fil3, NULL, routine, &d3);
	pthread_join(fil1, NULL);
	pthread_join(fil2, NULL);
	pthread_join(fil3, NULL);
	pthread_mutex_destroy(&verrou);
	return (0);
}
