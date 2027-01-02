#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        printf("Usage: %s <nbrs>\n", argv[0]);
        return (1);
    }
    int nb_codeurs;
    int i;
    int gauche;
    int droite;

    nb_codeurs = atoi(argv[1]);
    i = 0;
    while (i < nb_codeurs)
    {
        gauche = i;
        droite = (i + 1) % nb_codeurs;
        printf("Codeur %d : dongle gauche = %d, dongle droite = %d\n",
			i + 1, gauche, droite);
        i++;
    }
    return (0);
}