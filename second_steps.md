# Mini-leçons C — de l'étape 2 jusqu'aux étapes 3 et 4 de Codexion

Tu sais déjà : printf, variables, if/while, fonctions, pointeurs, struct, threads, mutex, gettimeofday (voir `easy_steps.md`).

Ici on apprend les **nouveaux** concepts nécessaires pour :
- **Étape 3 :** créer **plusieurs** codeurs et leurs dongles avec `malloc`
- **Étape 4 :** faire le cycle compiler → déboguer → réorganiser, **sans deadlock**

Compile toujours avec :
```bash
cc -Wall -Wextra -Werror -pthread fichier.c -o test && ./test
```

---

## Leçon 1 — `malloc` : demander de la mémoire

**Ce qu'on apprend :** réserver de la mémoire quand on ne connaît pas la taille à l'avance.

```c
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	int	*tableau;

	tableau = malloc(sizeof(int) * 3);
	if (!tableau)
	{
		printf("erreur de memoire\n");
		return (1);
	}
	tableau[0] = 10;
	tableau[1] = 20;
	tableau[2] = 30;
	printf("%d %d %d\n", tableau[0], tableau[1], tableau[2]);
	free(tableau);
	return (0);
}
```

**Pas à pas :**
```
malloc(sizeof(int) * 3)
   |         |        |
   |         |        +-- 3 cases
   |         +-- chaque case fait la taille d'un int (4 octets)
   +-- renvoie l'adresse du début du bloc
```

| Étape | Ce qui se passe |
|-------|-----------------|
| `malloc(...)` | Le système réserve un bloc de mémoire et donne son adresse |
| `if (!tableau)` | On vérifie que `malloc` n'a pas échoué (il renvoie `NULL` si plus de place) |
| `tableau[0] = 10` | On écrit dans la 1re case, comme un tableau normal |
| `free(tableau)` | **Obligatoire** : on rend la mémoire au système |

**La règle d'or : chaque `malloc` doit avoir son `free`.**

**Exercice 1.1 :** Demande un nombre `n` à l'utilisateur via `argv[1]`, crée un tableau de `n` entiers, remplis-le avec 0, 1, 2... et affiche-le.

**Exercice 1.2 :** Que se passe-t-il si tu oublies le `free` ? Rien de visible... mais c'est une **fuite de mémoire**. Essaie avec `valgrind ./test` si tu l'as installé.

---

## Leçon 2 — `malloc` pour un tableau de structs

**Ce qu'on apprend :** créer dynamiquement plusieurs structs.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_joueur
{
	int		id;
	int		score;
}	t_joueur;

int	main(void)
{
	t_joueur	*joueurs;
	int			n;
	int			i;

	n = 4;
	joueurs = malloc(sizeof(t_joueur) * n);
	if (!joueurs)
		return (1);
	memset(joueurs, 0, sizeof(t_joueur) * n);
	i = 0;
	while (i < n)
	{
		joueurs[i].id = i + 1;
		joueurs[i].score = (i + 1) * 100;
		i++;
	}
	i = 0;
	while (i < n)
	{
		printf("Joueur %d : score %d\n", joueurs[i].id, joueurs[i].score);
		i++;
	}
	free(joueurs);
	return (0);
}
```

**L'image en mémoire :**
```
joueurs ---> [ joueur 0 | joueur 1 | joueur 2 | joueur 3 ]
               id=1       id=2       id=3       id=4
               score=100   score=200  score=300  score=400
```

- `joueurs[i]` est une struct complète, donc on utilise le **point** : `joueurs[i].id`
- `memset(joueurs, 0, ...)` met tout à zéro d'un coup (tous les id et score = 0)

> Dans Codexion, on fait exactement ça :
> `coders = malloc(sizeof(t_coder) * nb_coders)` crée le tableau de codeurs.

**Exercice 2.1 :** Crée un tableau de 3 `t_joueur` avec `malloc`. Donne des scores, puis affiche le joueur avec le meilleur score.

---

## Leçon 3 — `malloc` pour un tableau de mutex

**Ce qu'on apprend :** créer dynamiquement les dongles (un mutex par dongle).

```c
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	pthread_mutex_t	*verrous;
	int				n;
	int				i;

	n = 4;
	verrous = malloc(sizeof(pthread_mutex_t) * n);
	if (!verrous)
		return (1);
	i = 0;
	while (i < n)
	{
		pthread_mutex_init(&verrous[i], NULL);
		i++;
	}
	printf("4 verrous crees avec succes\n");
	pthread_mutex_lock(&verrous[0]);
	printf("verrou 0 pris\n");
	pthread_mutex_unlock(&verrous[0]);
	printf("verrou 0 rendu\n");
	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&verrous[i]);
		i++;
	}
	free(verrous);
	return (0);
}
```

**Le schéma :**
```
verrous ---> [ mutex 0 | mutex 1 | mutex 2 | mutex 3 ]
                 ↓         ↓         ↓         ↓
              dongle 0  dongle 1  dongle 2  dongle 3
```

Chaque mutex est créé avec `pthread_mutex_init` et détruit avec `pthread_mutex_destroy`.
On accède au mutex numéro `i` avec `&verrous[i]` (l'adresse de la case `i`).

> Dans Codexion, `data->dongles` est ce tableau. On écrit :
> `pthread_mutex_lock(&data->dongles[i])` pour prendre le dongle numéro `i`.

**Exercice 3.1 :** Crée 3 mutex, lock le numéro 1, affiche un message, unlock. Puis détruis et free.

---

## Leçon 4 — Le modulo `%` et l'index circulaire

**Ce qu'on apprend :** faire "revenir au début" quand on dépasse la fin.

```c
#include <stdio.h>

int	main(void)
{
	int	nb_codeurs;
	int	i;
	int	gauche;
	int	droite;

	nb_codeurs = 4;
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
```

Résultat :
```
Codeur 1 : dongle gauche = 0, dongle droite = 1
Codeur 2 : dongle gauche = 1, dongle droite = 2
Codeur 3 : dongle gauche = 2, dongle droite = 3
Codeur 4 : dongle gauche = 3, dongle droite = 0    <-- retour au debut !
```

**Comment marche `%` (modulo) :**
```
0 % 4 = 0     (0 / 4 = 0 reste 0)
1 % 4 = 1     (1 / 4 = 0 reste 1)
2 % 4 = 2
3 % 4 = 3
4 % 4 = 0     <-- ça recommence !
5 % 4 = 1
```

**L'image de la table ronde :**
```
        dongle 0
  Codeur 1     Codeur 4
dongle 1          dongle 3
  Codeur 2     Codeur 3
        dongle 2
```

Le codeur 4 (index 3) a le dongle gauche 3 et le dongle droite **0** (car `(3+1) % 4 = 0`).
C'est le dongle partagé avec le codeur 1. La table est **ronde**.

> Dans Codexion, `init_one_coder` utilise exactement ce calcul :
> `right_id = (i + 1) % data->rules.nb_coders`

**Exercice 4.1 :** Affiche la même chose pour 5, puis 2, puis 1 codeur. Avec 1 codeur, que vaut `(0 + 1) % 1` ?

**Exercice 4.2 :** Affiche les voisins : "Codeur 3 est entre Codeur 2 et Codeur 4". Pour le premier et le dernier, utilise `%`.

---

## Leçon 5 — Lancer plusieurs threads en boucle

**Ce qu'on apprend :** créer un tableau de threads et les attendre tous.

```c
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_info
{
	int	id;
}	t_info;

void	*routine(void *arg)
{
	t_info	*info;

	info = (t_info *)arg;
	usleep(info->id * 100000);
	printf("Thread %d a fini\n", info->id);
	return (NULL);
}

int	main(void)
{
	int			n;
	pthread_t	*threads;
	t_info		*infos;
	int			i;

	n = 4;
	threads = malloc(sizeof(pthread_t) * n);
	infos = malloc(sizeof(t_info) * n);
	if (!threads || !infos)
		return (1);
	i = 0;
	while (i < n)
	{
		infos[i].id = i + 1;
		pthread_create(&threads[i], NULL, routine, &infos[i]);
		i++;
	}
	i = 0;
	while (i < n)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	printf("Tous les threads sont finis\n");
	free(threads);
	free(infos);
	return (0);
}
```

**Les deux boucles :**
```
Boucle 1 : créer         Boucle 2 : attendre
pthread_create(0)         pthread_join(0)
pthread_create(1)         pthread_join(1)
pthread_create(2)         pthread_join(2)
pthread_create(3)         pthread_join(3)
```

**Important :** on crée **d'abord tous** les threads, puis on les attend **tous**.
Si on faisait `create` puis `join` dans la même boucle, les threads tourneraient un par un, pas en parallèle.

**Chaque thread reçoit son propre `&infos[i]` :** jamais la même adresse.
Si on passait `&i` à tous, ils recevraient tous la même valeur (celle de `i` au moment où ils démarrent, qui a peut-être déjà changé).

> Dans Codexion, `run_simulation` fait exactement ça :
> une boucle `pthread_create` puis une boucle `pthread_join`.

**Exercice 5.1 :** Lance 6 threads. Chacun affiche `"Bonjour du thread X"`. Vérifie que l'ordre varie d'un lancement à l'autre (c'est normal : les threads sont indépendants).

---

## Leçon 6 — Le log mutex (protéger l'affichage)

**Ce qu'on apprend :** empêcher deux threads de mélanger leurs messages.

**Sans protection :**
```c
void	*routine(void *arg)
{
	int	*id;

	id = (int *)arg;
	printf("Thread %d dit : bonjour\n", *id);
	printf("Thread %d dit : au revoir\n", *id);
	return (NULL);
}
```

Résultat possible (mélange) :
```
Thread 1 dit : bonjThread 2 dit : bonjour
our
Thread 2 dit : au revoir
Thread 1 dit : au revoir
```

**Avec un log mutex :**
```c
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct s_info
{
	int				id;
	pthread_mutex_t	*log_mutex;
}	t_info;

void	*routine(void *arg)
{
	t_info	*info;

	info = (t_info *)arg;
	pthread_mutex_lock(info->log_mutex);
	printf("Thread %d dit : bonjour\n", info->id);
	pthread_mutex_unlock(info->log_mutex);
	pthread_mutex_lock(info->log_mutex);
	printf("Thread %d dit : au revoir\n", info->id);
	pthread_mutex_unlock(info->log_mutex);
	return (NULL);
}

int	main(void)
{
	pthread_t		threads[3];
	t_info			infos[3];
	pthread_mutex_t	log_mutex;
	int				i;

	pthread_mutex_init(&log_mutex, NULL);
	i = 0;
	while (i < 3)
	{
		infos[i].id = i + 1;
		infos[i].log_mutex = &log_mutex;
		pthread_create(&threads[i], NULL, routine, &infos[i]);
		i++;
	}
	i = 0;
	while (i < 3)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	pthread_mutex_destroy(&log_mutex);
	return (0);
}
```

Maintenant chaque `printf` est **encadré** par `lock` / `unlock`. Un seul thread écrit à la fois.

**La règle :** lock → printf → unlock. Chaque message sort **en entier**, sans mélange.

> Dans Codexion, `print_status` fait exactement ça :
> ```c
> void print_status(t_data *data, int id, char *msg)
> {
>     pthread_mutex_lock(&data->log_mutex);
>     printf("%ld %d %s\n", get_time_ms() - data->start_time, id, msg);
>     pthread_mutex_unlock(&data->log_mutex);
> }
> ```

**Exercice 6.1 :** Lance 5 threads. Chacun affiche 3 lignes. Sans mutex, observe le mélange. Avec mutex, vérifie que chaque ligne est complète.

---

## Leçon 7 — `ft_sleep` : dormir précisément

**Ce qu'on apprend :** attendre un nombre exact de millisecondes.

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

void	ft_sleep(long ms)
{
	long	start;

	start = get_time_ms();
	while (get_time_ms() - start < ms)
		usleep(500);
}

int	main(void)
{
	long	debut;

	debut = get_time_ms();
	printf("debut : 0 ms\n");
	ft_sleep(300);
	printf("apres 300 ms : %ld ms\n", get_time_ms() - debut);
	ft_sleep(500);
	printf("apres 800 ms : %ld ms\n", get_time_ms() - debut);
	return (0);
}
```

**Pourquoi ne pas juste faire `usleep(300000)` ?**

`usleep` n'est pas très précis : il peut dormir un peu plus longtemps que demandé.
Avec notre boucle, on vérifie l'heure **toutes les 0,5 ms**. Dès que le temps est écoulé, on sort.

```
usleep(500)  = dort 0.5 ms
while(...)   = vérifie "est-ce que 300 ms sont passées ?"
               si oui → sort
               si non → dort encore 0.5 ms
```

> Dans Codexion, `ft_sleep` est utilisé pour `time_to_compile`, `time_to_debug`, et `time_to_refactor`.
> Pendant `ft_sleep`, le thread ne fait rien d'autre qu'attendre.

**Exercice 7.1 :** Écris un programme qui mesure la précision : appelle `ft_sleep(200)` et affiche le vrai temps écoulé. Répète 5 fois. L'erreur devrait être < 2 ms.

---

## Leçon 8 — Le cycle de travail (machine à états)

**Ce qu'on apprend :** enchaîner compiler → déboguer → réorganiser → recommencer.

```c
#include <stdio.h>
#include <unistd.h>

void	simuler_cycle(int id, int cycle)
{
	printf("Codeur %d : cycle %d - compile\n", id, cycle);
	usleep(200000);
	printf("Codeur %d : cycle %d - debug\n", id, cycle);
	usleep(200000);
	printf("Codeur %d : cycle %d - refactor\n", id, cycle);
	usleep(200000);
}

int	main(void)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		simuler_cycle(1, i + 1);
		i++;
	}
	printf("Codeur 1 a fini ses 3 cycles\n");
	return (0);
}
```

**Le cycle répété :**
```
         ┌──────────────────────────────────┐
         ▼                                  │
  prendre 2 dongles                         │
         │                                  │
  ► COMPILER (time_to_compile ms)           │
         │                                  │
  poser 2 dongles                           │
         │                                  │
  ► DEBUGUER (time_to_debug ms)             │
         │                                  │
  ► REORGANISER (time_to_refactor ms)       │
         │                                  │
         └────── nb_compiles fois ──────────┘
```

Chaque étape du cycle dure un temps précis. Le codeur ne fait **rien d'autre** pendant ce temps.

> Dans Codexion, la fonction `do_cycle` fait exactement une itération de ce cycle,
> et `coder_routine` appelle `do_cycle` en boucle `nb_compiles` fois.

**Exercice 8.1 :** Modifie `simuler_cycle` pour prendre les durées en paramètre (compile = 100ms, debug = 50ms, refactor = 50ms). Vérifie que les temps correspondent.

---

## Leçon 9 — Le deadlock (blocage) et comment l'éviter

**Ce qu'on apprend :** pourquoi tous les threads peuvent se bloquer pour toujours, et la solution.

**Le problème :** imagine 2 codeurs et 2 dongles.
```
Codeur 1 veut : dongle 0 (gauche), puis dongle 1 (droite)
Codeur 2 veut : dongle 1 (gauche), puis dongle 0 (droite)
```

Si les deux commencent en même temps :
```
Codeur 1 prend dongle 0        Codeur 2 prend dongle 1
Codeur 1 attend dongle 1 ...   Codeur 2 attend dongle 0 ...
         ↑                              ↑
         └── attend l'autre ─────────────┘
                 DEADLOCK !
```

Chacun tient un dongle et attend celui de l'autre. Personne ne lâche. **C'est fini.**

**La solution : toujours prendre le plus petit numéro d'abord.**

```c
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t	dongle[2];

void	*codeur_safe(void *arg)
{
	int	id;

	id = *(int *)arg;
	pthread_mutex_lock(&dongle[0]);
	printf("Codeur %d a pris dongle 0\n", id);
	usleep(1000);
	pthread_mutex_lock(&dongle[1]);
	printf("Codeur %d a pris dongle 1 -> compile !\n", id);
	usleep(100000);
	pthread_mutex_unlock(&dongle[1]);
	pthread_mutex_unlock(&dongle[0]);
	printf("Codeur %d a fini\n", id);
	return (NULL);
}

int	main(void)
{
	pthread_t	t1;
	pthread_t	t2;
	int			id1;
	int			id2;

	id1 = 1;
	id2 = 2;
	pthread_mutex_init(&dongle[0], NULL);
	pthread_mutex_init(&dongle[1], NULL);
	pthread_create(&t1, NULL, codeur_safe, &id1);
	pthread_create(&t2, NULL, codeur_safe, &id2);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_mutex_destroy(&dongle[0]);
	pthread_mutex_destroy(&dongle[1]);
	return (0);
}
```

**Pourquoi ça marche :**
```
Les deux veulent dongle 0 d'abord.
→ Un seul l'obtient. L'autre attend.
→ Le premier prend aussi dongle 1, compile, et les rend.
→ L'autre peut enfin avancer.
→ Pas de cycle d'attente = pas de deadlock.
```

**La règle : on numérote les dongles. On prend toujours le plus petit numéro d'abord.**

> Dans Codexion, `init_one_coder` trie les deux dongles :
> ```c
> if (left_id < right_id)
>     first = gauche, second = droite
> else
>     first = droite, second = gauche
> ```
> Le codeur 4 (dongles 3 et 0) prend d'abord le dongle **0**, pas le 3.

**Exercice 9.1 :** Modifie le code pour que les codeurs prennent **d'abord leur gauche** (sans tri). Avec 2 codeurs, lance le programme 10 fois. Il va se bloquer (Ctrl+C pour le tuer). Remets le tri et vérifie que ça ne bloque plus jamais.

---

## Leçon 10 — Passer les données partagées via une struct

**Ce qu'on apprend :** rassembler toutes les informations partagées dans une seule struct.

```c
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

typedef struct s_data
{
	pthread_mutex_t	log_mutex;
	long			start_time;
}	t_data;

typedef struct s_worker
{
	int		id;
	t_data	*data;
}	t_worker;

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	say(t_data *data, int id, char *msg)
{
	pthread_mutex_lock(&data->log_mutex);
	printf("%ld %d %s\n", get_time_ms() - data->start_time, id, msg);
	pthread_mutex_unlock(&data->log_mutex);
}

void	*routine(void *arg)
{
	t_worker	*w;

	w = (t_worker *)arg;
	say(w->data, w->id, "commence");
	usleep(200000);
	say(w->data, w->id, "fini");
	return (NULL);
}

int	main(void)
{
	t_data		data;
	t_worker	workers[3];
	pthread_t	threads[3];
	int			i;

	pthread_mutex_init(&data.log_mutex, NULL);
	data.start_time = get_time_ms();
	i = 0;
	while (i < 3)
	{
		workers[i].id = i + 1;
		workers[i].data = &data;
		pthread_create(&threads[i], NULL, routine, &workers[i]);
		i++;
	}
	i = 0;
	while (i < 3)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	pthread_mutex_destroy(&data.log_mutex);
	return (0);
}
```

Résultat :
```
0 1 commence
0 2 commence
0 3 commence
200 1 fini
200 2 fini
200 3 fini
```

**L'architecture :**
```
  t_data (partagee)                 t_worker (un par thread)
 ┌────────────────┐               ┌──────────────────┐
 │ log_mutex      │◄──────────────│ *data             │
 │ start_time     │               │ id = 1            │
 └────────────────┘               └──────────────────┘
         ▲                        ┌──────────────────┐
         └────────────────────────│ *data             │
                                  │ id = 2            │
                                  └──────────────────┘
```

Tous les workers pointent vers la **même** `t_data`. Chaque worker a son propre `id`.

> Dans Codexion, c'est exactement la même chose :
> `t_data` = données partagées (dongles, log_mutex, start_time, rules)
> `t_coder` = données propres à chaque codeur (id, compile_count, pointeurs vers dongles)
> `coder->data` = le pointeur vers les données partagées

**Exercice 10.1 :** Ajoute un champ `int nb_workers` dans `t_data`. Utilise `malloc` pour créer les workers et les threads dynamiquement. N'oublie pas `free`.

---

## Exercice final C — Recoder l'étape 3 (plusieurs codeurs)

Recrée la partie "initialisation" toi-même, sans regarder le code existant.

**Consigne :** écris un programme qui :
1. Parse les 8 arguments (réutilise le parsing de l'étape 1).
2. Crée avec `malloc` un tableau de `nb_coders` mutex (les dongles). *(Leçon 3)*
3. Initialise chaque mutex avec `pthread_mutex_init`. *(Leçon 3)*
4. Crée avec `malloc` un tableau de `nb_coders` structs `t_coder`. *(Leçon 2)*
5. Donne à chaque codeur ses dongles gauche et droite, circulairement. *(Leçon 4)*
6. Trie les dongles : le plus petit numéro en `first`, le plus grand en `second`. *(Leçon 9)*
7. Crée un log mutex. *(Leçon 6)*
8. Lance tous les threads. Chacun affiche juste `"X has taken a dongle"` sur son dongle `first`, puis sort. *(Leçon 5)*
9. Attends tous les threads, détruis les mutex, libère la mémoire.

**Squelette de `init_one_coder` :**
```c
static void	init_one_coder(t_coder *c, int i, t_data *data)
{
	int	left_id;
	int	right_id;

	c->id = i + 1;
	c->compile_count = 0;
	c->data = data;
	left_id = i;
	right_id = (i + 1) % data->rules.nb_coders;
	/* a toi : si left_id < right_id, first = gauche, second = droite */
	/*         sinon, first = droite, second = gauche                 */
}
```

**Test :**
```bash
./codexion 4 5000 200 200 200 1 0 fifo
```
Tu dois voir 4 messages `"has taken a dongle"`, sans mélange et sans blocage.

---

## Exercice final D — Recoder l'étape 4 (le cycle de travail)

**Consigne :** modifie le programme de l'exercice C pour que chaque codeur :

1. Prenne ses 2 dongles dans l'ordre (`first` puis `second`). *(Leçon 9)*
2. Affiche `"has taken a dongle"` deux fois. *(Leçon 6)*
3. Affiche `"is compiling"` et dorme `time_to_compile` ms. *(Leçons 7, 8)*
4. Rende les 2 dongles (`pthread_mutex_unlock`).
5. Affiche `"is debugging"` et dorme `time_to_debug` ms.
6. Affiche `"is refactoring"` et dorme `time_to_refactor` ms.
7. Répète tout ça `nb_compiles` fois. *(Leçon 8)*
8. Garde le cas spécial : si `nb_coders == 1`, prend 1 seul dongle et attend le burnout.

**Squelette de `do_cycle` :**
```c
static void	do_cycle(t_coder *c)
{
	/* 1. lock first  + print "has taken a dongle" */
	/* 2. lock second + print "has taken a dongle" */
	/* 3. print "is compiling" + ft_sleep           */
	/* 4. unlock first + unlock second              */
	/* 5. print "is debugging" + ft_sleep           */
	/* 6. print "is refactoring" + ft_sleep         */
}
```

**Squelette de `coder_routine` :**
```c
void	*coder_routine(void *arg)
{
	t_coder	*c;
	int		i;

	c = (t_coder *)arg;
	i = 0;
	while (i < c->data->rules.nb_compiles)
	{
		do_cycle(c);
		c->compile_count++;
		i++;
	}
	return (NULL);
}
```

**Tests :**
```bash
# 1 codeur : doit afficher "burned out"
./codexion 1 800 200 200 200 5 0 fifo

# 2 codeurs, 3 compiles : doit se terminer sans blocage
./codexion 2 5000 200 200 200 3 0 fifo

# 4 codeurs, 5 compiles : le vrai test anti-deadlock
./codexion 4 800 200 200 200 5 0 fifo
```

Le dernier test doit se terminer en environ 3 secondes, sans se bloquer.
Lance-le **10 fois** pour être sûr.

---

## Récapitulatif : quelle leçon prépare quoi

| Leçon | Concept | Utilisé dans |
|-------|---------|-------------|
| 1 | `malloc` et `free` | Créer les tableaux de codeurs, dongles, threads |
| 2 | Tableau de structs via `malloc` | `coders = malloc(sizeof(t_coder) * n)` |
| 3 | Tableau de mutex via `malloc` | `dongles = malloc(sizeof(pthread_mutex_t) * n)` |
| 4 | Modulo `%`, index circulaire | `right_id = (i + 1) % nb_coders` |
| 5 | Plusieurs threads (create + join) | `run_simulation` : boucle create puis boucle join |
| 6 | Log mutex | `print_status` : un seul thread écrit à la fois |
| 7 | `ft_sleep` précis | Attendre `time_to_compile`, `debug`, `refactor` |
| 8 | Cycle de travail (machine à états) | `do_cycle` : prendre → compiler → debug → refactor |
| 9 | Deadlock et prévention | `init_one_coder` : trier `first` / `second` |
| 10 | Struct partagée `t_data` | `coder->data` pointe vers les données communes |

---

## Ce qui vient après (étapes 5, 6, 7)

| Étape | Ce qu'on ajoute | Concepts nouveaux |
|-------|----------------|-------------------|
| 5 | Le moniteur (surveillant) | Thread dédié, lecture protégée, flag STOP |
| 6 | File d'attente, cooldown, FIFO/EDF | `pthread_cond_t`, heap (file de priorité) |
| 7 | Nettoyage final | `valgrind`, `-fsanitize=thread`, README |
