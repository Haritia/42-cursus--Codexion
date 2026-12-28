# Mini-leçons C — de zéro jusqu'aux étapes 1 et 2 de Codexion

Chaque leçon dure 5–10 minutes. Tape le code, compile, lance, **puis lis l'explication**.
Compile toujours avec :
```bash
cc -Wall -Wextra -Werror fichier.c -o test && ./test
```
(Ajoute `-pthread` uniquement quand on utilise les threads, à partir de la leçon 12.)

---

## Leçon 1 — Afficher du texte avec `printf`

**Ce qu'on apprend :** `#include`, `main`, `printf`, `return`.

```c
#include <stdio.h>

int	main(void)
{
	printf("Bonjour le monde\n");
	return (0);
}
```

**Explication ligne par ligne :**
- `#include <stdio.h>` : on importe la boîte à outils qui contient `printf`.
- `int main(void)` : le point de départ du programme. `int` = il rend un nombre. `void` = il ne prend rien.
- `printf("...")` : affiche du texte. `\n` = retour à la ligne.
- `return (0)` : dit au système « tout s'est bien passé ».

**Exercice 1.1 :** Affiche ton prénom et ton âge sur deux lignes séparées.

**Exercice 1.2 :** Affiche `42` en utilisant `printf("%d\n", 42);` — le `%d` est remplacé par le nombre.

---

## Leçon 2 — Les variables : `int`, `long`, `char`

**Ce qu'on apprend :** déclarer une variable, lui donner une valeur, l'afficher.

```c
#include <stdio.h>

int	main(void)
{
	int		age;
	long	grande_valeur;
	char	lettre;

	age = 20;
	grande_valeur = 1000000;
	lettre = 'A';
	printf("age = %d\n", age);
	printf("grande_valeur = %ld\n", grande_valeur);
	printf("lettre = %c\n", lettre);
	return (0);
}
```

**Les types utilisés dans Codexion :**
| Type | Taille | Sert à | Format printf |
|------|--------|--------|---------------|
| `int` | petit nombre | nb_coders, id | `%d` |
| `long` | grand nombre | temps en ms | `%ld` |
| `char` | 1 caractère | lettres dans une chaîne | `%c` |

**Exercice 2.1 :** Déclare `int a` et `int b`, donne-leur des valeurs, affiche leur somme avec `printf("%d\n", a + b)`.

**Exercice 2.2 :** Déclare `long ms = 86400000;` et affiche `"Un jour = 86400000 ms"`.

---

## Leçon 3 — Les conditions : `if`, `else`

**Ce qu'on apprend :** tester une valeur et choisir quoi faire.

```c
#include <stdio.h>

int	main(void)
{
	int	nombre;

	nombre = 5;
	if (nombre > 0)
		printf("positif\n");
	else if (nombre == 0)
		printf("zero\n");
	else
		printf("negatif\n");
	return (0);
}
```

**Les opérateurs de comparaison :**
| Symbole | Signification |
|---------|---------------|
| `==` | est égal à |
| `!=` | est différent de |
| `<` | plus petit que |
| `>` | plus grand que |
| `<=` | plus petit ou égal |
| `>=` | plus grand ou égal |
| `&&` | ET (les deux sont vrais) |
| `||` | OU (au moins un est vrai) |
| `!` | NON (inverse vrai/faux) |

**Exercice 3.1 :** Mets `nombre = -3` et vérifie que le programme affiche `"negatif"`.

**Exercice 3.2 :** Écris un `if` qui affiche `"OK"` si `nombre >= 1 && nombre <= 10`, sinon `"hors limite"`.

---

## Leçon 4 — La boucle `while`

**Ce qu'on apprend :** répéter une action tant qu'une condition est vraie.

```c
#include <stdio.h>

int	main(void)
{
	int	i;

	i = 0;
	while (i < 5)
	{
		printf("i = %d\n", i);
		i++;
	}
	return (0);
}
```

- `i++` est le raccourci de `i = i + 1`.
- La boucle tourne tant que `i < 5` : elle affiche 0, 1, 2, 3, 4.

**Exercice 4.1 :** Affiche les nombres de 10 à 1 (en descendant).

**Exercice 4.2 :** Parcours la chaîne `"hello"` lettre par lettre :
```c
	char	*mot;
	int		i;

	mot = "hello";
	i = 0;
	while (mot[i] != '\0')
	{
		printf("%c\n", mot[i]);
		i++;
	}
```
Le `'\0'` marque la fin de toute chaîne en C. `mot[i]` donne la lettre à la position `i`.

---

## Leçon 5 — Les chaînes de caractères et `argv`

**Ce qu'on apprend :** `argc`, `argv`, et comment un programme reçoit des informations au lancement.

```c
#include <stdio.h>

int	main(int argc, char **argv)
{
	int	i;

	printf("Tu as tape %d mots\n", argc);
	i = 0;
	while (i < argc)
	{
		printf("argv[%d] = %s\n", i, argv[i]);
		i++;
	}
	return (0);
}
```

Compile et lance :
```bash
cc -Wall -Wextra -Werror test.c -o test
./test bonjour 42 fifo
```

Résultat :
```
Tu as tape 4 mots
argv[0] = ./test
argv[1] = bonjour
argv[2] = 42
argv[3] = fifo
```

- `argc` = le nombre de mots (y compris le nom du programme).
- `argv[0]` = le nom du programme, `argv[1]` = le premier argument, etc.
- `argv[i]` est une chaîne (`char *`), pas un nombre ! `"42"` est du texte, pas le nombre 42.

**Exercice 5.1 :** Écris un programme qui affiche `"Error"` et `return (1)` si `argc != 3`, sinon affiche les 2 arguments.

**Exercice 5.2 :** Vérifie que `argv[1]` ne contient que des chiffres :
```c
	i = 0;
	while (argv[1][i])
	{
		if (argv[1][i] < '0' || argv[1][i] > '9')
		{
			printf("pas un nombre\n");
			return (1);
		}
		i++;
	}
	printf("c'est un nombre\n");
```

> C'est exactement ce que fait `ft_str_is_number` dans notre parsing.c !

---

## Leçon 6 — Transformer du texte en nombre

**Ce qu'on apprend :** convertir `"123"` en l'entier `123`, caractère par caractère.

```c
#include <stdio.h>

int	main(void)
{
	char	*texte;
	long	nombre;
	int		i;

	texte = "4567";
	nombre = 0;
	i = 0;
	while (texte[i] >= '0' && texte[i] <= '9')
	{
		nombre = nombre * 10 + (texte[i] - '0');
		i++;
	}
	printf("texte = \"%s\", nombre = %ld\n", texte, nombre);
	return (0);
}
```

**Comment ça marche, pas à pas :**
```
Début : nombre = 0
Lettre '4' : nombre = 0 * 10 + 4  = 4
Lettre '5' : nombre = 4 * 10 + 5  = 45
Lettre '6' : nombre = 45 * 10 + 6 = 456
Lettre '7' : nombre = 456 * 10 + 7 = 4567
```

Le truc : `'4' - '0'` donne `4`. En C, chaque caractère a un numéro (table ASCII).
`'0'` = 48, `'1'` = 49, ..., `'9'` = 57. Donc `'4' - '0'` = 52 − 48 = 4.

> C'est exactement ce que fait `ft_atol` dans notre parsing.c !

**Exercice 6.1 :** Modifie le programme pour lire `argv[1]` au lieu de `"4567"`. Compile et lance `./test 800`.

**Exercice 6.2 :** Ajoute un test de dépassement : si `nombre > 2147483647`, affiche `"trop grand"`.

---

## Leçon 7 — Les fonctions

**Ce qu'on apprend :** découper le code en morceaux réutilisables.

```c
#include <stdio.h>

int	est_un_chiffre(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	str_est_nombre(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!est_un_chiffre(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	main(void)
{
	printf("\"123\" -> %d\n", str_est_nombre("123"));
	printf("\"12a\" -> %d\n", str_est_nombre("12a"));
	printf("\"abc\" -> %d\n", str_est_nombre("abc"));
	return (0);
}
```

Résultat : `1`, `0`, `0` (1 = vrai, 0 = faux).

**Anatomie d'une fonction :**
```
type_de_retour    nom_de_la_fonction(paramètres)
{
    // corps
    return (valeur);
}
```

- `int est_un_chiffre(char c)` : prend un caractère, rend 1 (vrai) ou 0 (faux).
- `!` devant une valeur l'inverse : `!0` = 1, `!1` = 0.

**Exercice 7.1 :** Écris une fonction `long texte_vers_nombre(char *str)` qui combine les leçons 6 et 7.

**Exercice 7.2 :** Écris un `main` qui utilise `str_est_nombre` et `texte_vers_nombre` sur `argv[1]`.

---

## Leçon 8 — Les pointeurs (la base)

**Ce qu'on apprend :** `*` et `&`, la différence entre une valeur et son adresse.

```c
#include <stdio.h>

void	doubler(int *ptr)
{
	*ptr = *ptr * 2;
}

int	main(void)
{
	int	x;

	x = 5;
	printf("avant : %d\n", x);
	doubler(&x);
	printf("apres : %d\n", x);
	return (0);
}
```

Résultat : `avant : 5`, `apres : 10`.

**L'image :**
```
x est une boîte qui contient 5.
&x = l'adresse de la boîte (où elle se trouve en mémoire).
ptr reçoit cette adresse.
*ptr = "ce qu'il y a dans la boîte pointée par ptr" = 5.
*ptr = *ptr * 2 : on écrit 10 dans la boîte de x.
```

| Symbole | Signification | Exemple |
|---------|---------------|---------|
| `int x` | une boîte contenant un nombre | `x = 5` |
| `&x` | l'adresse de la boîte | `0x7fff...` |
| `int *ptr` | une variable qui contient une adresse | `ptr = &x` |
| `*ptr` | le contenu de la boîte pointée | `*ptr` vaut 5 |

**Pourquoi c'est utile :** quand on passe `&rules` à une fonction, elle peut **modifier** la struct directement, pas une copie.

**Exercice 8.1 :** Écris une fonction `void mettre_a_zero(int *ptr)` qui met `*ptr = 0`. Teste dans `main`.

**Exercice 8.2 :** Écris `void echanger(int *a, int *b)` qui échange les valeurs de `a` et `b`.

---

## Leçon 9 — Les `struct` (boîte à plusieurs cases)

**Ce qu'on apprend :** regrouper plusieurs variables dans une seule boîte.

```c
#include <stdio.h>

typedef struct s_animal
{
	char	*nom;
	int		age;
	int		pattes;
}	t_animal;

void	afficher(t_animal animal)
{
	printf("%s a %d ans et %d pattes\n",
		animal.nom, animal.age, animal.pattes);
}

int	main(void)
{
	t_animal	chat;

	chat.nom = "Mimi";
	chat.age = 3;
	chat.pattes = 4;
	afficher(chat);
	return (0);
}
```

- `typedef struct s_animal { ... } t_animal;` : on fabrique un nouveau type `t_animal`.
- `chat.nom` : on accède à la case `nom` de la struct `chat` avec le **point**.

**Exercice 9.1 :** Crée une struct `t_regles` avec `int nb_joueurs` et `long temps_max`. Remplis-la et affiche-la.

---

## Leçon 10 — Pointeur vers struct et la flèche `->`

**Ce qu'on apprend :** passer une struct par adresse et utiliser `->`.

```c
#include <stdio.h>

typedef struct s_animal
{
	char	*nom;
	int		age;
}	t_animal;

void	vieillir(t_animal *animal)
{
	animal->age = animal->age + 1;
}

int	main(void)
{
	t_animal	chat;

	chat.nom = "Mimi";
	chat.age = 3;
	printf("avant : %s a %d ans\n", chat.nom, chat.age);
	vieillir(&chat);
	printf("apres : %s a %d ans\n", chat.nom, chat.age);
	return (0);
}
```

**La règle simple :**
| Situation | On utilise | Exemple |
|-----------|-----------|---------|
| Variable struct directe | le point `.` | `chat.age` |
| Pointeur vers struct | la flèche `->` | `animal->age` |

`animal->age` est le raccourci de `(*animal).age`.

> Dans Codexion, la fonction `coder_alone` reçoit un pointeur `t_coder *coder`,
> donc on écrit `coder->id`, `coder->rules->time_to_burnout`, etc.

**Exercice 10.1 :** Écris une fonction `void remplir(t_animal *a, char *nom, int age)` qui remplit la struct.

**Exercice 10.2 :** Crée une struct `t_regles` comme celle de Codexion (juste `nb_coders` et `time_to_burnout`). Passe-la à une fonction `afficher_regles(t_regles *r)` qui utilise `->`.

---

## Leçon 11 — `memset`, `strcmp`, et le cast `(type)`

**Ce qu'on apprend :** trois outils utilisés dans Codexion.

```c
#include <stdio.h>
#include <string.h>

typedef struct s_boite
{
	int		a;
	int		b;
	long	c;
}	t_boite;

int	main(void)
{
	t_boite	boite;
	char	*mot;

	memset(&boite, 0, sizeof(t_boite));
	printf("a=%d b=%d c=%ld\n", boite.a, boite.b, boite.c);
	mot = "fifo";
	if (strcmp(mot, "fifo") == 0)
		printf("c'est fifo\n");
	else if (strcmp(mot, "edf") == 0)
		printf("c'est edf\n");
	else
		printf("inconnu\n");
	printf("cast : %d\n", (int)42L);
	return (0);
}
```

| Fonction | Ce qu'elle fait | Utilisation dans Codexion |
|----------|-----------------|--------------------------|
| `memset(&var, 0, taille)` | Remplit toute la mémoire de zéros | Initialiser `t_coder` à zéro |
| `strcmp(a, b)` | Compare deux chaînes. Rend 0 si identiques | Vérifier `"fifo"` ou `"edf"` |
| `(int)valeur` | Force le type | Convertir `long` en `int` |

**Exercice 11.1 :** Crée ta struct `t_regles`, remplis-la à zéro avec `memset`, vérifie que tous les champs valent 0.

---

## Leçon 12 — Les threads (fils d'exécution)

**Ce qu'on apprend :** créer un thread, lui passer un argument, l'attendre.

Compile avec `-pthread` :
```bash
cc -Wall -Wextra -Werror -pthread test.c -o test
```

```c
#include <pthread.h>
#include <stdio.h>

void	*dire_bonjour(void *arg)
{
	char	*nom;

	nom = (char *)arg;
	printf("Bonjour, je suis %s\n", nom);
	return (NULL);
}

int	main(void)
{
	pthread_t	fil;

	pthread_create(&fil, NULL, dire_bonjour, "Alice");
	pthread_join(fil, NULL);
	printf("Le thread est fini\n");
	return (0);
}
```

**Pas à pas :**
1. `pthread_create(&fil, NULL, dire_bonjour, "Alice")` :
   - Crée un nouveau fil qui exécute `dire_bonjour`.
   - `"Alice"` est passé comme argument (`void *arg`).
2. Dans `dire_bonjour`, on **caste** l'argument : `(char *)arg`.
3. `pthread_join(fil, NULL)` : le main attend que le fil finisse.

**Le `void *` :** c'est un pointeur « universel ». Il peut pointer vers n'importe quoi.
Mais il faut le caster au bon type pour l'utiliser : `(char *)arg`, `(t_coder *)arg`, etc.

**Exercice 12.1 :** Passe un `int *` au thread au lieu d'une chaîne. Le thread affiche le nombre.
```c
	int	nombre;

	nombre = 42;
	pthread_create(&fil, NULL, ma_fonction, &nombre);
```

**Exercice 12.2 :** Passe une struct au thread :
```c
typedef struct s_info
{
	int		id;
	char	*message;
}	t_info;
```
Le thread affiche `"Thread 1 dit : coucou"`.

> C'est exactement ce que fait `coder_alone` dans main.c : il reçoit un `void *arg`,
> le caste en `t_coder *`, puis utilise `coder->id`, `coder->rules->time_to_burnout`.

---

## Leçon 13 — Le mutex (la clé des toilettes)

**Ce qu'on apprend :** `pthread_mutex_init`, `lock`, `unlock`, `destroy`.

```c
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
	usleep(100000);
	printf("Thread %d : je le rends\n", data->id);
	pthread_mutex_unlock(data->verrou);
	return (NULL);
}

int	main(void)
{
	pthread_t		fil1;
	pthread_t		fil2;
	pthread_mutex_t	verrou;
	t_data			d1;
	t_data			d2;

	pthread_mutex_init(&verrou, NULL);
	d1.id = 1;
	d1.verrou = &verrou;
	d2.id = 2;
	d2.verrou = &verrou;
	pthread_create(&fil1, NULL, routine, &d1);
	pthread_create(&fil2, NULL, routine, &d2);
	pthread_join(fil1, NULL);
	pthread_join(fil2, NULL);
	pthread_mutex_destroy(&verrou);
	return (0);
}
```

**Ce qui se passe :**
```
Thread 1 : j'ai le verrou       <-- il lock
  (100 ms passent)
Thread 1 : je le rends           <-- il unlock
Thread 2 : j'ai le verrou       <-- maintenant c'est son tour
  (100 ms passent)
Thread 2 : je le rends
```

Le mutex garantit qu'**un seul thread** utilise la ressource à la fois.
L'autre attend à la ligne `pthread_mutex_lock` jusqu'à ce que le premier fasse `unlock`.

> Dans Codexion, chaque dongle est protégé par un mutex.
> `pthread_mutex_lock(coder->left_dongle)` = « je prends le dongle ».

**Exercice 13.1 :** Enlève les `lock`/`unlock`, lance plusieurs fois. Tu verras les messages mélangés.

**Exercice 13.2 :** Remets le mutex. Ajoute un 3e thread. Vérifie qu'ils passent un par un.

---

## Leçon 14 — Mesurer le temps avec `gettimeofday`

**Ce qu'on apprend :** obtenir l'heure en millisecondes.

```c
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	main(void)
{
	long	debut;

	debut = get_time_ms();
	printf("debut : 0 ms\n");
	usleep(500000);
	printf("apres usleep : %ld ms\n", get_time_ms() - debut);
	return (0);
}
```

Résultat : environ `500 ms`.

**Explication :**
- `gettimeofday` remplit une struct avec les secondes et les microsecondes.
- `tv.tv_sec * 1000` : secondes → millisecondes.
- `tv.tv_usec / 1000` : microsecondes → millisecondes.
- On soustrait `debut` pour avoir le temps écoulé depuis le début.
- `usleep(500000)` dort 500 000 microsecondes = 500 ms.

> C'est exactement `get_time_ms` dans utils.c et la boucle d'attente de `coder_alone` !

**Exercice 14.1 :** Écris une boucle `while` qui attend 2 secondes :
```c
	while (get_time_ms() - debut < 2000)
		usleep(500);
	printf("2 secondes ecoulees : %ld ms\n", get_time_ms() - debut);
```

---

## Leçon 15 — Les headers (fichier `.h`)

**Ce qu'on apprend :** séparer le code en plusieurs fichiers.

Crée 3 fichiers :

**outils.h :**
```c
#ifndef OUTILS_H
# define OUTILS_H

# include <stdio.h>

int	additionner(int a, int b);

#endif
```

**outils.c :**
```c
#include "outils.h"

int	additionner(int a, int b)
{
	return (a + b);
}
```

**principal.c :**
```c
#include "outils.h"

int	main(void)
{
	printf("3 + 4 = %d\n", additionner(3, 4));
	return (0);
}
```

Compile les deux `.c` ensemble :
```bash
cc -Wall -Wextra -Werror principal.c outils.c -o test && ./test
```

**Les trois rôles :**
| Fichier | Rôle |
|---------|------|
| `.h` (header) | La **vitrine** : liste ce qui existe, sans le code |
| `.c` (source) | Le **contenu** : le vrai code des fonctions |
| `#ifndef` / `#define` / `#endif` | Protection contre les inclusions en double |

> C'est exactement l'organisation de Codexion :
> `codexion.h` déclare les structs et les prototypes,
> `parsing.c`, `utils.c`, `main.c` contiennent le code.

**Exercice 15.1 :** Ajoute une fonction `int multiplier(int a, int b)` dans `outils.h` et `outils.c`. Utilise-la dans `principal.c`.

---

## Exercice final A — Recoder l'étape 1 (parsing)

Tu as maintenant tous les outils. Recrée `parsing.c` toi-même, sans regarder le code existant.

**Consigne :** écris un programme qui :
1. Vérifie qu'il y a exactement 9 arguments (`argc == 9`). *(Leçon 5)*
2. Vérifie que les 7 premiers sont des nombres (chiffres uniquement). *(Leçons 4, 5, 7)*
3. Les convertit en `long`, rejette si > 2147483647. *(Leçon 6)*
4. Vérifie que le 8e est `"fifo"` ou `"edf"` avec `strcmp`. *(Leçon 11)*
5. Range tout dans une `struct t_rules`. *(Leçons 9, 10)*
6. Affiche toutes les valeurs pour vérifier.

**Squelette pour commencer :**
```c
#include <stdio.h>
#include <string.h>

typedef struct s_rules
{
	int		nb_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		nb_compiles;
	long	dongle_cooldown;
	int		scheduler;
}	t_rules;

/* a toi d'ecrire : */
/* int ft_str_is_number(char *str)   -- lecon 7 */
/* long ft_atol(char *str)           -- lecon 6 */
/* int parse_args(int argc, char **argv, t_rules *rules) -- lecon 10 */

int	main(int argc, char **argv)
{
	t_rules	rules;

	if (parse_args(argc, argv, &rules) != 0)
	{
		printf("Error\n");
		return (1);
	}
	printf("nb_coders = %d\n", rules.nb_coders);
	printf("time_to_burnout = %ld\n", rules.time_to_burnout);
	printf("scheduler = %d (0=fifo, 1=edf)\n", rules.scheduler);
	return (0);
}
```

**Test :**
```bash
cc -Wall -Wextra -Werror test.c -o test
./test 4 800 200 100 100 5 50 fifo    # doit afficher les valeurs
./test 4 800 200 100 100 5 50 lol     # doit afficher Error
./test abc 800 200 100 100 5 50 fifo  # doit afficher Error
./test 1 800                           # doit afficher Error (pas assez d'arguments)
```

---

## Exercice final B — Recoder l'étape 2 (un seul codeur)

**Consigne :** écris un programme qui :
1. Parse les 8 arguments (réutilise ton exercice A).
2. Crée une struct `t_coder` avec `id`, `start_time`, `last_compile`, un pointeur vers `t_rules`, et un pointeur `left_dongle`. *(Leçons 9, 10)*
3. Crée un mutex pour le dongle. *(Leçon 13)*
4. Lance un thread qui : *(Leçon 12)*
   - Prend le dongle (`pthread_mutex_lock`).
   - Affiche `"0 1 has taken a dongle"` avec le vrai timestamp. *(Leçon 14)*
   - Attend en boucle jusqu'à `time_to_burnout`. *(Leçon 14)*
   - Affiche `"800 1 burned out"`.
   - Rend le dongle (`pthread_mutex_unlock`).
5. Attend le thread (`pthread_join`), détruit le mutex.

**Test :**
```bash
cc -Wall -Wextra -Werror -pthread *.c -o codexion
./codexion 1 800 200 200 200 5 0 fifo
```

**Résultat attendu :**
```
0 1 has taken a dongle
800 1 burned out
```

---

## Récapitulatif : quelle leçon prépare quoi

| Leçon | Concept | Utilisé dans |
|-------|---------|-------------|
| 1 | printf | Partout |
| 2 | int, long, char | Types des struct |
| 3 | if, else, comparaisons | Parsing, validation |
| 4 | while | Parcours de chaîne, boucle d'attente |
| 5 | argc, argv | parse_args |
| 6 | Texte → nombre | ft_atol |
| 7 | Fonctions | Tout le code |
| 8 | Pointeurs `*`, `&` | Passer une struct à une fonction |
| 9 | struct, `.` | t_rules, t_coder |
| 10 | Pointeur struct, `->` | coder->id, coder->rules->time_to_burnout |
| 11 | memset, strcmp, cast | Initialisation, scheduler |
| 12 | Threads, void * | pthread_create, coder_alone |
| 13 | Mutex | Protéger les dongles |
| 14 | gettimeofday | get_time_ms, boucle de burnout |
| 15 | Header .h | Organisation multi-fichiers |
