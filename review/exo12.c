#include <pthread.h>
#include <stdio.h>

void	*dire_bonjour(void *arg)
{
	char	*nom;

	nom = (char *)arg;
	printf("Bonjour, je suis %s\n", nom);
	return (NULL);
}

// char    *fn_greet(void *arg)
// {
//     char *name;

//     name = (char *)arg;
//     printf("Hello %s\n", name);
    
// }


// ------------------------exo12.1---------------------
void    *fn_add_number(void *a)
{
    int x;
    int y;
    
    x = *(int *)a;
    y = 42;
    printf("fn_add_number(a=%d, b=%d)\n", x, y);
    return (NULL);
}

// ----------------------exo12.2------------------- 

typedef struct s_info
{
    int		id;
    char	*message;
}	t_info;

void *print_message(void *n)
{
	t_info info = *(t_info *)n;
	printf("Le thread %d a dit: %s", info.id, info.message);
	return (NULL);
}

int	main(void)
{
	pthread_t	fil;

	int	a;
	t_info info;
	info.id = 1;
	info.message = "Hello";

	a = 1024;
	printf("exo12.1\n");
	pthread_create(&fil, NULL, fn_add_number, &a);
    pthread_join(fil, NULL);
	printf("exo12.2\n");
	pthread_create(&fil, NULL, print_message, &info);
    pthread_join(fil, NULL);
	printf("Le thread est fini\n");
	return (0);
}
