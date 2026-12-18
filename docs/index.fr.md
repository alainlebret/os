# Programmation système POSIX

![Processus de l'espace utilisateur et objets du noyau (fichier, tube, sémaphore, file de messages, socket, signal), reliés par leurs appels système](../figures/programmation-systeme.svg)

Les exemples de ce site accompagnent mon cours de systèmes d'exploitation,
présenté de 2011 à 2014 à l'université Paris-Est Créteil et depuis 2016 à
l'ENSICAEN. Chaque exemple est un programme court et complet qui montre un
mécanisme d'un système POSIX : créer un processus, partager de la mémoire,
synchroniser des threads, communiquer par une socket. Chaque page ci-dessous
décrit les exemples d'un chapitre, puis montre leur code. *This site is also
available [in English](https://alainlebret.com/os/).*

## Chapitres

| Chapitre | Thèmes |
| :--- | :--- |
| [Processus](../exemplier/process/README.fr.md) | `fork()`, `exec()`, `wait()`, zombies et orphelins, groupes de processus |
| [Scripts shell](../exemplier/shell/README.fr.md) | Variables, substitutions, tests, boucles et fonctions en Bash |
| [Fichiers et répertoires](../exemplier/files/README.fr.md) | `open()`, `read()`, `write()`, offset partagé après `fork()`, systèmes de fichiers |
| [Mémoire](../exemplier/memory/README.fr.md) | Organisation d'un processus en mémoire, `mmap()`, taille de page |
| [Synchronisation](../exemplier/synchronization/README.fr.md) | Situations de compétition, mutex, sémaphores, variables de condition, verrous de fichiers |
| [Communication entre processus](../exemplier/interprocess/README.fr.md) | Signaux, tubes, files de messages, mémoire partagée, minuteries |
| [Sockets](../exemplier/interprocess/sockets/README.fr.md) | Clients et serveurs TCP et UDP, serveurs itératifs et concurrents |
| [Multiplexage des entrées-sorties](../exemplier/multiplexing/README.fr.md) | `select()` et `poll()` |
| [Threads](../exemplier/threads/README.fr.md) | Threads POSIX, arguments, variables partagées, threads détachés |
| [Divers](../exemplier/various/README.fr.md) | Autres exemples |
| [Exemples en Rust](../exemplier-rust/README.fr.md) | Une partie des exemples en C, réécrits en Rust avec la crate `nix` |

Commencez par [Pour commencer](getting-started.fr.md) pour les compiler et les
lancer.

Le code est sur [GitHub](https://github.com/alainlebret/os), sous licence
[Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0).
