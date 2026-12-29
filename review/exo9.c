#include <stdio.h>

// struct: regroupe des variable
typedef struct s_rules
{
    int     nb_joueur;
    long    temps_max;
}   t_rules;

// fonction qui appel un struct t_rules: le type (~~type hint)
void    afficher(t_rules rules)
{
    printf("%d joueur ont %ld temps de jeux max\n",
        rules.nb_joueur, rules.temps_max);
}

void temps(t_rules *rule)
{
    printf("old temps %ld\n", rule->temps_max);
    rule->temps_max = 586;
    printf("New temps %ld\n", rule->temps_max);
}
    
int main(void)
{
    t_rules    codexion;
        
    codexion.nb_joueur = 3;
    codexion.temps_max = 1024;
    afficher(codexion);
    temps(&codexion);
    return (0);
}