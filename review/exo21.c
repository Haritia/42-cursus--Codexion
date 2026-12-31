
#include <stdio.h>
#include <stdlib.h>

int	main(int argc, char **argv)
{
	if (argc < 1)
		return (1);

	int n = atoi(argv[1]);
	int *coders = malloc(sizeof(int) * n);
	if (!coders)
	{
		printf("erreur de memoire\n");
		return (1);
	}
	int i = 0;
	while (i < n)
	{
		coders[i] = (i + 1) * 10;
		printf("coders[%d] : %d\n", i, coders[i]);
		i++;
	}
	free(coders);
}