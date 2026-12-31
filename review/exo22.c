#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_joueur
{
	int	id;
	int	score;
}		t_joueur;

int	main(void)
{
	t_joueur	*joueur;
	int			n;
	int			i;
	n = 3;
	joueur = malloc(sizeof(t_joueur) * n);
	if (!joueur)
		return (1);
	memset(joueur, 0, sizeof(t_joueur) * n);
	int best = 0;
	int gg = 0;
	i = 0;
	while (i < n)
	{
		joueur[i].id = i + 1;
		joueur[i].score = (i + 1) * 100;
		if (best < joueur[i].score)
		{
			best = joueur[i].score;
			gg = joueur[i].id;
		}
		printf("Joueur %d : score %d\n", joueur[i].id, joueur[i].score);
		i++;
	}

	printf("Lemeilleur joueur est joueur[%d] avec un score de %d", gg, best);
	free(joueur);
	return (0);
}