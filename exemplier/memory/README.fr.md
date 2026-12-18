# Exemples sur la mémoire

Cette section contient des exemples liés à la gestion de la mémoire en C. Voici la liste des fichiers sources, avec leur description et un lien vers leur contenu.

| Fichier           | Description                                                               | Lien |
|-------------------|---------------------------------------------------------------------------|------|
| `memory_01.c`     | Illustre l'obtention de la taille de page de la mémoire virtuelle         | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_01.c) |
| `memory_02.c`     | Montre la carte mémoire d'un processus simple                             | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_02.c) |
| `memory_03.c`     | Montre la carte mémoire d'un processus utilisant une bibliothèque dynamique | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_03.c) |
| `memory_04.c`     | Allocations sur le tas à observer dans la carte mémoire (`/proc/<PID>/maps` sous Linux, `vmmap <PID>` sous macOS) ; un arrêt par Ctrl-C avant `free()` n'est pas une vraie fuite (voir `memory_05a.c` pour en avoir une)                 | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_04.c) |
| `memory_05a.c`    | Une vraie fuite de mémoire : une fonction alloue un tableau et se termine sans le libérer, son adresse est donc perdue (à lancer avec `valgrind --leak-check=full`) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_05a.c) |
| `memory_05b.c`    | Libère la mémoire avant de se terminer, même après Ctrl-C : le gestionnaire positionne un indicateur, `sigsuspend()` attend sans situation de compétition | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_05b.c) |
| `memory_06.c`     | Affiche l'organisation complète de la mémoire d'un processus (texte, données, BSS, tas, pile) à l'aide des symboles externes `etext`, `edata`, `end` (sous macOS : `get_etext()`, `get_edata()`, `get_end()`, que le compilateur signale comme obsolètes : les avertissements sont attendus) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_06.c) |
| `memory_07.c`     | Affiche les adresses de fonctions, d'une variable locale (pile), d'un petit bloc (tas) et d'un grand bloc, que la glibc alloue par `mmap()` hors du tas | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_07.c) |
| `mmap1.c`         | Projette un fichier en mémoire avec `mmap()` (taille obtenue par `fstat()` sur le descripteur ouvert), l'écrit sur le terminal, puis lit la projection comme un tableau                         | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap1.c) |
| `mmap2.c`         | Illustre la projection d'un fichier sur un segment de mémoire avec une autre approche | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap2.c) |
| `page_size.c` | Affiche la taille de page avec la fonction POSIX `sysconf(_SC_PAGESIZE)` (variante POSIX de `memory_01.c`) (cours, chapitre "Mémoire virtuelle") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/page_size.c) |
| `mmap_toupper.c` | Modifie un fichier sur place au travers d'une projection `MAP_SHARED` (le convertit en majuscules) (cours, chapitre "Mémoire virtuelle") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap_toupper.c) |
| `mmap_anonymous.c` | Alloue 1 Gio avec une projection anonyme (`MAP_ANONYMOUS`) ; seule la page touchée reçoit un cadre de page (cours, chapitre "Mémoire virtuelle") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap_anonymous.c) |
