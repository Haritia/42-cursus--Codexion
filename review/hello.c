#include <pthread.h>
#include <stdio.h>

void	*say_hello(void *arg)
{
	int	*number;

	number = (int *)arg;
	printf("Bonjour, je suis le codeur %d\n", *number);
	return (NULL);
}

int	main(void)
{
	pthread_t	thread;
	int			id;

	id = 1;
	if (pthread_create(&thread, NULL, say_hello, &id) != 0)
		return (1);
	pthread_join(thread, NULL);
	printf("Le codeur a fini\n");
	return (0);
}