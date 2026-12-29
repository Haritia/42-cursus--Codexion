#include <stdio.h>

typedef struct s_animal
{
	char	*name;
	int		age;
}	t_animal;

void	vieillir(t_animal *animal)
{
	animal->age = animal->age + 1;
}

void remplir(t_animal *a, char *name, int age)
{
    a->name = name;
    a->age = age;
}

int	exo1(void)
{
	t_animal	chat;

    remplir(&chat, "Kitty", 6);
	printf("avant : %s a %d ans\n", chat.name, chat.age);
	vieillir(&chat);
	printf("apres : %s a %d ans\n", chat.name, chat.age);
	return (0);
}

// --------------------Exercice 10.2---------------------------

typedef struct s_rules
{
    int     nb_coders;
    long    time_to_burnout;
}           t_rules;

void affichet_regles(t_rules *r)
{
    printf("There is %d coders with %ld time to live\n",
    r->nb_coders, r->time_to_burnout);
}

int main(void)
{
    t_rules rule;
    rule.nb_coders = 3;
    rule.time_to_burnout = 1024;
    affichet_regles(&rule);
}