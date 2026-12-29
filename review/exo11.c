#include <stdio.h>
#include <string.h>

typedef struct s_boite
{
    int     a;
    int     b;
    long    c;
}   t_boite;

int example(void)
{
    t_boite boite;
    char    *mot;

    memset(&boite, 0, sizeof(t_boite));
    printf("a=%d b=%d c=%ld\n", boite.a, boite.b, boite.c);
    mot ="fifo";
    if (strcmp(mot,"fifo") == 0)
        printf("c'est fifo\n");
    else if (strcmp(mot, "edf") == 0)
        printf("c'est edf\n");
    else
        printf("inconnu\n");
    printf("cast : %d\n", (int)42L);
    return (0);
}

// -------------------exo11.1----------------
typedef struct s_rules
{
    int     nb_coders;
    long    time_to_complie;
    long    time_to_debug;
    char    *scheduler;
}   t_rules;

int main(void)
{
    t_rules r;

    printf("nb_coders=%d, time_to_compile=%ld, time_to_debug=%ld, scheduler=%s\n",
    r.nb_coders = 3, r.time_to_complie = 1000, r.time_to_debug= 200, r.scheduler = "fifo");

    memset(&r, 0, sizeof(t_rules));
    printf("nb_coders=%d, time_to_compile=%ld, time_to_debug=%ld, scheduler=%s\n",
    r.nb_coders, r.time_to_complie, r.time_to_debug, r.scheduler);
    return (0);
}
