# Programmation système POSIX

![Processus de l'espace utilisateur et objets du noyau (fichier, tube, sémaphore, file de messages, socket, signal), reliés par leurs appels système](assets/programmation-systeme.svg)

Les exemples de ce site accompagnent mon cours de systèmes d'exploitation,
présenté de 2011 à 2014 à l'université Paris-Est Créteil et depuis 2016 à
l'ENSICAEN. Chaque exemple est un programme court et complet qui montre un
mécanisme d'un système POSIX : créer un processus, partager de la mémoire,
synchroniser des threads, communiquer par une socket. Chaque page ci-dessous
décrit les exemples d'un chapitre, puis montre leur code. *This site is also
available [in English](https://alainlebret.github.io/os/).*

## Chapitres

| Chapitre | Thèmes |
| :--- | :--- |
| [Processus](c/1_process.md) | `fork()`, `exec()`, `wait()`, zombies et orphelins, groupes de processus |
| [Scripts shell](c/2_shell.md) | Variables, substitutions, tests, boucles et fonctions en Bash |
| [Fichiers et répertoires](c/3_files.md) | `open()`, `read()`, `write()`, offset partagé après `fork()`, systèmes de fichiers |
| [Mémoire](c/4_memory.md) | Organisation d'un processus en mémoire, `mmap()`, taille de page |
| [Synchronisation](c/5_synchronization.md) | Situations de compétition, mutex, sémaphores, variables de condition, verrous de fichiers |
| [Communication entre processus](c/6_interprocess.md) | Signaux, tubes, files de messages, mémoire partagée, minuteries |
| [Sockets](c/7_sockets.md) | Clients et serveurs TCP et UDP, serveurs itératifs et concurrents |
| [Multiplexage des entrées-sorties](c/8_multiplexing.md) | `select()` et `poll()` |
| [Threads](c/9_threads.md) | Threads POSIX, arguments, variables partagées, threads détachés |
| [Divers](c/10_various.md) | Autres exemples |
| [Exemples en Rust](rust.md) | Une partie des exemples en C, réécrits en Rust avec la crate `nix` |

Commencez par [Pour commencer](getting-started.md) pour les compiler et les
lancer.

Le code est sur [GitHub](https://github.com/alainlebret/os), sous licence
[Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0).
