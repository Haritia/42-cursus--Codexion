#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int	lesson(void)
{
	pthread_mutex_t *padlock;
	int             n;
	int             i;

	n = 4;
	padlock = malloc(sizeof(pthread_mutex_t) * n);
	if (!padlock)
		return (1);
    i = 0;
    while (i < n)
    {
        pthread_mutex_init(&padlock[i], NULL);
        i++;
    }
    printf("4 verrous crees avec succes\n");
	printf("%d\n", pthread_mutex_lock(&padlock[0]));
	printf("%p\n", (void *)padlock); // pointer
    printf("verrou 0 pris\n");
	printf("%d\n", pthread_mutex_unlock(&padlock[0]));
	printf("verrou 0 rendu\n");
    while (i > 0)
    {
        pthread_mutex_destroy(&padlock[i - 1]);
        i--;
    }
    free(padlock);
    return (0);
}

// ------------------exo3--------------------------

int main(int argc, char **argv)
{
    pthread_mutex_t *dongle;
    int             i;
    int             n;
    
    if (argc != 2)
    {
        printf("usage: %s <nbr>", argv[0]);
        return (1);
    }
    n = atoi(argv[1]);
    dongle = malloc(sizeof(pthread_mutex_t) * n);
    if (!dongle)
        return (1);
    i = 0;
    while (i < n)
    {
        pthread_mutex_init(&dongle[i], NULL);
        i ++;
    }
    printf("%s dongle a ete cree.\n", argv[1]);
    pthread_mutex_lock(&dongle[1]);
    printf("dongle 1 est pris.\n");
    pthread_mutex_unlock(&dongle[1]);
    printf("dongle 1 est libere.\n");
    while (i > n)
    {
        pthread_mutex_destroy(&dongle[i - 1]);
        i--;
    }
    free(dongle);
    return (0);
}