Je t'explique le projet depuis le début, avec un dessin de la table.

## 1. L'objectif, avec une image de tous les jours

Imagine **4 amis assis autour d'une table ronde**, pour manger des nouilles.

- Pour manger, il faut **2 baguettes**.
- Il y a **seulement une baguette entre deux voisins** : 4 amis, 4 baguettes.
- Donc les voisins doivent **partager**. Ils ne peuvent pas tous manger en même temps.
- Si un ami reste **trop longtemps sans manger**, il s'évanouit. Le jeu est fini.
- Les amis **ne se parlent pas**.

**Ton travail :** écrire un programme en C qui **organise le partage**, pour que personne ne s'évanouisse.

| Dans le projet | Dans notre histoire |
|---|---|
| Codeur (*coder*) | Un ami |
| Dongle (petite clé USB) | Une baguette |
| Compiler (*compile*) | Manger (il faut 2 dongles) |
| Déboguer (*debug*), puis réorganiser le code (*refactor*) | Deux pauses, sans baguettes |
| *Burnout* (épuisement) | S'évanouir de faim |
| *Cooldown* | La baguette doit être lavée avant d'être reprise |

Chaque codeur répète : **prendre 2 dongles → compiler → les poser → déboguer → réorganiser → recommencer**.

## 2. Les mots techniques

- **Thread (fil d'exécution) :** une personne qui agit toute seule, en même temps que les autres. Un codeur = un thread.
- **Mutex :** la clé des toilettes dans un café. Une seule personne a la clé. Les autres attendent qu'elle la rende. Ici, chaque dongle a son mutex.
- **Variable de condition (`pthread_cond_t`) :** une sonnette. Tu attends tranquillement, et on te sonne quand il y a du nouveau.
- **Moniteur :** un surveillant avec un chronomètre. Il regarde si quelqu'un attend depuis trop longtemps.
- **Ordonnanceur (*scheduler*) :** la règle pour choisir qui passe en premier.
  - `fifo` : comme à la boulangerie, le premier arrivé est servi.
  - `edf` : comme aux urgences, le plus en danger passe d'abord.
- **File de priorité (*heap*) :** la liste d'attente qui garde toujours le prochain à servir en haut.

## 3. Les 3 pièges

1. **Blocage (*deadlock*) :** chacun prend la baguette de gauche et attend celle de droite. Tout le monde attend pour toujours.
2. **Famine (*starvation*) :** deux amis rapides mangent tout le temps, et un troisième n'a jamais son tour.
3. **Messages mélangés :** deux personnes parlent en même temps. Il faut un mutex pour écrire à l'écran.

## 4. Les étapes, une par une

1. **Lire les 8 informations** données au lancement, et refuser les erreurs.
2. **Créer 1 seul codeur** (le cas le plus simple, ci-dessous).
3. **Créer plusieurs codeurs et leurs dongles**, avec les mutex.
4. **Faire le cycle** compiler, déboguer, réorganiser, et éviter le blocage.
5. **Ajouter le surveillant** (le moniteur).
6. **Ajouter le lavage** (*cooldown*), puis les règles `fifo` et `edf`.
7. **Nettoyer** : libérer la mémoire, écrire le `Makefile` et le `README` (en anglais).

Deux règles à respecter dès le début : **pas de variables globales** (déclarées en dehors des fonctions) et **seulement les fonctions autorisées** par le sujet.

## 5. Le cas le plus simple : 1 seul codeur

Avec 1 codeur, il y a **1 seul dongle**. Il en faut 2 pour compiler. Donc il prend le dongle, il attend, puis il s'épuise.

Voici un premier exercice, avec un temps limite de 800 millisecondes. Crée le fichier `main.c` :

```c
#include <pthread.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	*coder_alone(void *arg)
{
	pthread_mutex_t	*dongle;
	long			start;

	dongle = (pthread_mutex_t *)arg;
	start = get_time_ms();
	pthread_mutex_lock(dongle);
	printf("%ld 1 has taken a dongle\n", get_time_ms() - start);
	while (get_time_ms() - start < 800)
		usleep(500);
	printf("%ld 1 burned out\n", get_time_ms() - start);
	pthread_mutex_unlock(dongle);
	return (NULL);
}

int	main(void)
{
	pthread_t		coder;
	pthread_mutex_t	dongle;

	if (pthread_mutex_init(&dongle, NULL) != 0)
		return (1);
	if (pthread_create(&coder, NULL, coder_alone, &dongle) != 0)
	{
		pthread_mutex_destroy(&dongle);
		return (1);
	}
	pthread_join(coder, NULL);
	pthread_mutex_destroy(&dongle);
	return (0);
}
```

Pour le lancer :

```bash
cc -Wall -Wextra -Werror -pthread main.c -o codexion
./codexion
```

Je l'ai testé, il affiche :

```
0 1 has taken a dongle
800 1 burned out
```

(Chez toi, le temps peut changer un peu, par exemple 801.)

### Comment lire ce code

| Ligne | Ce qu'elle fait |
|---|---|
| `get_time_ms` | Regarde l'heure, en millisecondes |
| `pthread_mutex_init` | Fabrique le dongle (la clé) |
| `pthread_create` | Le codeur arrive et commence à agir |
| `pthread_mutex_lock` | Il prend le dongle |
| `usleep` | Il dort un tout petit moment |
| `pthread_mutex_unlock` | Il repose le dongle |
| `pthread_join` | Le programme attend la fin du codeur |
| `pthread_mutex_destroy` | On range le dongle |

C'est un **exercice pour comprendre**, pas encore le projet : il ne lit pas les 8 informations et il n'a pas de moniteur.

**À toi :** change `800` en `2000`, et essaie de deviner le résultat avant de lancer. Ensuite, dis-moi quelle ligne reste difficile, et nous l'expliquerons avant de passer à la suite.
---
Voici les 7 mêmes étapes, découpées en petites sous-étapes. Elles vont **du plus facile au plus difficile**, et chaque étape utilise la précédente.

**Règle d'or :** fais une seule sous-étape à la fois. Compile et teste avant de passer à la suite.

## Étape 1 : lire les informations (facile)
*Avant le repas, on écrit les règles du jeu.*

- **1.1** Vérifier qu'il y a bien 8 informations (`argc == 9`).
- **1.2** Vérifier que les 7 premières contiennent seulement des chiffres. `-5`, `abc` et `2.5` sont refusés.
- **1.3** Transformer ces textes en nombres. Refuser les nombres trop grands, et 0 codeur.
- **1.4** Vérifier que la dernière est `fifo` ou `edf` (avec `strcmp`).
- **1.5** Ranger tout dans une `struct` (une boîte avec des cases).

✅ **Fini quand :** les bonnes commandes sont acceptées et les mauvaises affichent une erreur.

## Étape 2 : un seul codeur (facile)
*Un ami seul avec une baguette.*

- **2.1** Reprendre l'exercice `main.c` et le comprendre ligne par ligne.
- **2.2** Remplacer `800` par le `time_to_burnout` de l'étape 1.
- **2.3** Créer une `struct` pour le codeur : son numéro, son dongle, les règles.
- **2.4** Écrire une seule fonction qui affiche les messages.

✅ **Fini quand :** `./codexion 1 800 200 200 200 5 0 fifo` affiche `burned out` vers 800.

## Étape 3 : plusieurs codeurs (moyen)
*Les autres amis arrivent à table.*

- **3.1** Créer avec `malloc` un tableau de codeurs et un tableau de dongles.
- **3.2** Donner un mutex à chaque dongle.
- **3.3** Donner à chaque codeur son dongle de gauche et de droite. Le dernier partage avec le premier.
- **3.4** Ajouter un mutex pour les messages.
- **3.5** Créer tous les threads, puis les attendre avec `pthread_join`.

✅ **Fini quand :** avec 4 codeurs, chacun affiche un message avec son numéro, sans mélange.

## Étape 4 : le cycle de travail (moyen)
*Les amis mangent, puis font des pauses.*

- **4.1** Faire compiler **un seul** codeur : prendre 2 dongles, attendre, les poser.
- **4.2** Ajouter « déboguer » et « réorganiser ».
- **4.3** Répéter le cycle `number_of_compiles_required` fois.
- **4.4** Lancer tous les codeurs ensemble.
- **4.5** Éviter le blocage : chaque codeur prend d'abord le dongle qui a le **plus petit numéro**.
- **4.6** Garder le cas spécial : 1 codeur ne demande jamais un 2e dongle.

✅ **Fini quand :** `./codexion 4 800 200 200 200 5 0 fifo` se termine sans se bloquer.

## Étape 5 : le surveillant (plus difficile)
*Quelqu'un regarde la table avec un chronomètre.*

- **5.1** Noter l'heure du début de la dernière compilation de chaque codeur.
- **5.2** Compter les compilations de chaque codeur.
- **5.3** Protéger ces informations avec un mutex.
- **5.4** Créer le thread moniteur, qui vérifie environ chaque milliseconde.
- **5.5** Ajouter un panneau « STOP » (une variable protégée) que tous les codeurs lisent.
- **5.6** Arrêter si un codeur s'épuise, ou si tous ont assez compilé.
- **5.7** Ne plus afficher de message après `burned out`.

✅ **Fini quand :** `./codexion 4 310 200 100 100 5 0 fifo` annonce un épuisement et s'arrête.

## Étape 6 : la file d'attente (difficile)
*On organise qui prend la baguette, et quand.*

- **6.1** Ajouter à chaque dongle un état : « libre » ou « pris ». Le mutex protège cet état, il ne représente plus la baguette.
- **6.2** Si le dongle est pris, attendre la sonnette (`pthread_cond_wait`).
- **6.3** Ajouter le lavage : noter à quelle heure le dongle redevient libre (`pthread_cond_timedwait`).
- **6.4** Construire la file de priorité (*heap*) et la tester **seule**, avec des nombres.
- **6.5** Règle `fifo` : donner à chaque demande un numéro d'arrivée, comme un ticket.
- **6.6** Règle `edf` : servir d'abord celui qui s'épuisera le plus tôt.
- **6.7** En cas d'égalité, choisir une règle fixe (exemple : le plus petit numéro de codeur).
- **6.8** Au « STOP », réveiller tous ceux qui attendent (`pthread_cond_broadcast`).

✅ **Fini quand :** les tests des étapes 4 et 5 marchent encore, avec `fifo` et avec `edf`, avec et sans lavage.

## Étape 7 : finir proprement (moyen, mais long)
*On range la table.*

- **7.1** Libérer la mémoire et détruire les mutex et les sonnettes.
- **7.2** Chercher les oublis de mémoire avec `valgrind`.
- **7.3** Chercher les accès dangereux entre threads (option `-fsanitize=thread`).
- **7.4** Finir le `Makefile`.
- **7.5** Écrire le `README.md` en anglais, avec toutes les parties demandées par le sujet.
- **7.6** Expliquer ton code à un camarade, avec tes mots.

## À ne pas attendre jusqu'à la fin
À **chaque** étape : vérifie la **Norme** de 42, libère ta mémoire et garde une copie de ton travail avec Git.

**Ton prochain pas :** la sous-étape **1.1**. Écris-la, puis montre-moi ton code.