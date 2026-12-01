# Exemples de multiplexage des entrées-sorties

Cette section contient des exemples illustrant le multiplexage des entrées-sorties avec `select()` et `poll()`. Ces appels système permettent à un processus de surveiller simultanément plusieurs descripteurs de fichiers, en se bloquant jusqu'à ce qu'au moins l'un d'eux soit prêt pour une entrée-sortie ou qu'un délai d'attente expire. Ce schéma est fondamental pour les serveurs qui gèrent plusieurs clients et pour tout programme qui doit réagir à des événements provenant de plusieurs sources sans se bloquer.

## select()

`select()` surveille trois ensembles de descripteurs de fichiers (lecture, écriture, exception), représentés par des masques de bits `fd_set`. Il est limité à `FD_SETSIZE` descripteurs (généralement 1024) et impose de reconstruire les ensembles de descripteurs avant chaque appel.

| Fichier        | Description | Lien |
|----------------|-------------|------|
| `select_01.c`  | Surveille stdin avec un délai d'attente de 5 secondes : renvoie l'entrée en écho ou signale l'expiration du délai si aucune donnée n'arrive | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/8_multiplexing/src/select_01.c) |
| `select_02.c`  | Surveille simultanément deux tubes anonymes : lit les données de l'enfant qui écrit en premier, sans se bloquer sur l'autre | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/8_multiplexing/src/select_02.c) |
| `pipes_terminal_sequential.c` | Exemple fil rouge, version 1 : lit deux tubes et le terminal l'un après l'autre ; un `read()` bloquant retarde les autres sources (cours, chapitre "Multiplexage des entrées/sorties") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/8_multiplexing/src/pipes_terminal_sequential.c) |
| `pipes_terminal_select.c` | Exemple fil rouge, version 2 : lit deux tubes et le terminal avec `select()`, en reconstruisant le `fd_set` à chaque tour et en retirant les sources arrivées à EOF (cours, chapitre "Multiplexage des entrées/sorties") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/8_multiplexing/src/pipes_terminal_select.c) |

## poll()

`poll()` prend un tableau de descripteurs `struct pollfd`. Il n'a pas de limite `FD_SETSIZE`, n'impose pas de reconstruire l'ensemble de descripteurs à chaque appel et permet de retirer un descripteur en positionnant `.fd = -1`.

| Fichier      | Description | Lien |
|--------------|-------------|------|
| `poll_01.c`  | Même comportement que `select_01.c`, mais avec `poll()` : comparer les deux API côte à côte | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/8_multiplexing/src/poll_01.c) |
| `poll_02.c`  | Même comportement que `select_02.c`, mais avec `poll()` : montre le tableau `pollfd` stable et l'idiome de retrait par `.fd = -1` | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/8_multiplexing/src/poll_02.c) |
| `pipes_terminal_poll.c` | Exemple fil rouge, version 3 : identique à `pipes_terminal_select.c` avec `poll()` ; traitement de `POLLERR`/`POLLNVAL` et retrait par `.fd = -1` (cours, chapitre "Multiplexage des entrées/sorties") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/8_multiplexing/src/pipes_terminal_poll.c) |
