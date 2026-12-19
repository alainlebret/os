# Exemples de communication interprocessus

## Tubes

Cette sous-section contient des exemples d'utilisation des tubes pour la communication interprocessus en C. Vous trouverez ci-dessous la liste des fichiers sources avec des liens vers leur contenu.

| Fichier               | Description                                                                        | Lien                                                                                                         |
|-----------------------|------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------|
| `anonymous_pipe_01.c` | Le parent envoie des caractères à son enfant par un tube anonyme ; l'enfant compte les chiffres et les lettres                             | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/anonymous_pipe_01.c) |
| `anonymous_pipe_02.c` | Le parent envoie des entiers à son enfant par un tube anonyme ; -1 termine l'échange                             | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/anonymous_pipe_02.c) |
| `pipe_supervisor.c`   | Superviseur : lance une commande dans un enfant dont la sortie standard va dans un tube, la lit avec `poll()` jusqu'à une échéance (`CLOCK_MONOTONIC`), puis tue si besoin tout le groupe de processus de l'enfant (`setpgid()`, `kill(-pid, SIGKILL)`) et décode son état de terminaison. Sans argument, une démonstration de quatre cas : réussite, commande trop lente, échec, et processus en arrière-plan qui garde le tube ouvert | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/pipe_supervisor.c) |
| `color_changer.c`     | Processus Gtk qui crée le tube nommé `colorpipe` et change sa couleur de fond selon ce qu'il reçoit en entrée (à lancer en premier) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/color_changer.c)     |
| `color_sender.c`      | Processus qui envoie une couleur de fond à `color_changer` par un tube nommé       | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/color_sender.c)      |
| `mkfifo_client.c`     | Client qui envoie une requête à un serveur par un tube nommé                       | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/mkfifo_client.c)     |
| `mkfifo_server.c`     | Serveur qui renvoie le résultat d'une requête de calcul envoyée par un client par deux FIFO ; ignore `SIGPIPE` afin de pouvoir supprimer les FIFO si le client s'en va | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/mkfifo_server.c)     |
| `mkfifo_producer.c`   | Producteur qui crée le tube nommé `testfifo` (accepte `EEXIST`) et y envoie un message | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/mkfifo_producer.c)   |
| `mkfifo_consumer.c`   | Consommateur qui lit un message dans un tube nommé jusqu'à EOF, puis le supprime avec `unlink()` | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/mkfifo_consumer.c)   |
| `pipe_ls_grep.c`      | Reproduit le pipeline du shell `ls \| grep txt` avec `pipe()`, deux `fork()`, `dup2()` et `execlp()` (cours, chapitre "Tubes") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/pipe_ls_grep.c)      |
| `pipe_deadlock.c`     | Interblocage avec deux tubes : le parent et l'enfant lisent tous deux en premier ; une alarme de `DELAY` secondes met fin à la démonstration (cours, chapitre "Tubes") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/pipes/src/pipe_deadlock.c)     |

## Files de messages POSIX

Cette sous-section contient des exemples d'utilisation des files de messages POSIX pour la communication interprocessus en C. Vous trouverez ci-dessous la liste des fichiers sources avec des liens vers leur contenu.

| Fichier                | Description                                                      | Lien                                                                                                                   |
|------------------------|------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------|
| `message_sender.c`     | Envoie des messages à `message_viewer` par une file de messages  | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/message_sender.c)     |
| `message_viewer.c`     | Reçoit des messages de `message_sender` par une file de messages | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/message_viewer.c)     |
| `posix_msg_receiver.c` | Processus récepteur utilisant les mqueue POSIX                   | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/posix_msg_receiver.c) |
| `posix_msg_sender.c`   | Processus émetteur utilisant les mqueue POSIX : crée la file, envoie des horodatages jusqu'à Ctrl-C, puis la supprime avec `mq_unlink()` | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/posix_msg_sender.c)   |
| `mq_news_receiver.c`   | Crée la file `/news`, reçoit un message avec sa priorité, puis appelle `mq_unlink()` (Linux ; macOS via `macosx_mqueue`) (cours, chapitre "Files de messages") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/mq_news_receiver.c)   |
| `mq_news_sender.c`     | Envoie un message avec une priorité donnée à `/news` (`./mq_news_sender 10 BBB`) (Linux ; macOS via `macosx_mqueue`) (cours, chapitre "Files de messages") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/mq_news_sender.c)     |
| `print_spooler.c`      | Spouleur d'impression : crée la file `/print`, puis reçoit trois travaux, le plus prioritaire d'abord (démonstration du cours, chapitre "Files de messages" ; Linux, macOS via `macosx_mqueue`) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/print_spooler.c) |
| `print_job.c`          | Envoie un travail d'impression et sa priorité à `print_spooler` (`./bin/print_job 1 exam.pdf`) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/posix_messages/src/print_job.c) |


## Mémoire partagée

Cette sous-section contient des exemples d'utilisation de la mémoire partagée pour la communication interprocessus en C. Vous trouverez ci-dessous la liste des fichiers sources avec des liens vers leur contenu.

| Fichier                | Description                                                                   | Lien                                                                                                                  |
|------------------------|-------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------------|
| `color_displayer.c`    | Fenêtre Gtk qui dessine toutes les 500 ms une matrice de pixels colorés lue dans une mémoire partagée | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/color_displayer.c)    |
| `color_modifier.c`     | Processus qui écrit des couleurs aléatoires dans une mémoire partagée lue par `color_displayer` (sans synchronisation ; taille de la matrice entre 1 et 800 ; GTK 3 requis pour l'afficheur)     | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/color_modifier.c)     |
| `mmap_buffer_01.c`     | Le parent et l'enfant partagent un entier dans une projection anonyme, sans synchronisation (`sleep()` uniquement)          | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/mmap_buffer_01.c)     |
| `mmap_buffer_02.c`     | Producteur-consommateur avec un tampon circulaire en mémoire partagée et attente active (sans sémaphore)      | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/mmap_buffer_02.c)     |
| `mmap_buffer_03.c`     | Identique à `mmap_buffer_02.c` mais synchronisé par deux sémaphores System V (fonctions `P()` et `V()`)                  | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/mmap_buffer_03.c)     |
| `mmap_buffer_04.c`     | Plusieurs producteurs et consommateurs sur le même tampon : deux sémaphores de comptage et un sémaphore d'exclusion mutuelle (System V, `P()`/`V()`)                                                 | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/mmap_buffer_04.c)     |
| `posix_shm_client.c`   | Un client partageant de la mémoire avec un serveur (version client)           | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_client.c)   |
| `posix_shm_server.c`   | Un client partageant de la mémoire avec un serveur (version serveur)          | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_server.c)   |
| `posix_shm_simple_1.c` | Exemple avec des processus parent et enfant partageant de la mémoire          | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_simple_1.c) |
| `posix_shm_simple_2.c` | Autre exemple avec des processus parent et enfant partageant de la mémoire    | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_simple_2.c) |
| `posix_shm_simple_3.c` | Processus parent et enfant partageant deux structures d'une page chacune (`/pipeautique_simple3` ; `PAGESIZE` fixé à 4096 : échoue sous macOS Apple Silicon, dont les pages font 16 Kio)                 | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_simple_3.c) |
| `unix_shm.c`           | Processus enfants partageant une mémoire IPC/System V et un sémaphore POSIX   | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/unix_shm.c)           |
| `unix_shm_consumer.c`  | Consommateur utilisant une mémoire partagée IPC/System V                      | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/unix_shm_consumer.c)  |
| `unix_shm_producer.c`  | Producteur utilisant une mémoire partagée IPC/System V                        | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/unix_shm_producer.c)  |
| `posix_shm_spacebattle.c` | Crée, dimensionne, projette et libère un segment de mémoire partagée POSIX (cours, chapitre "Mémoire partagée") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_spacebattle.c) |
| `posix_shm_creator.c` | Créateur du segment `/example` : écrit une valeur et un message, attend l'appui sur Entrée, puis le supprime (cours, chapitre "Mémoire partagée") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_creator.c) |
| `posix_shm_consumer.c` | Consommateur lisant en lecture seule le segment existant `/example` (vérifie d'abord sa taille) (cours, chapitre "Mémoire partagée") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_consumer.c) |
| `posix_shm_fork_wait.c` | L'enfant écrit 25 entiers dans le segment, le parent l'attend, puis les lit (cours, chapitre "Mémoire partagée") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_fork_wait.c) |
| `posix_shm_two_pages.c` | Segment de deux pages projeté deux fois (décalage obtenu par `sysconf(_SC_PAGESIZE)`), échange entre parent et enfant (cours, chapitre "Mémoire partagée") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_two_pages.c) |
| `posix_shm_ping_pong.c` | Ping-pong parent/enfant synchronisé par deux sémaphores anonymes placés dans le segment (**Linux uniquement** : `sem_init()` n'est pas implémentée sous macOS) (cours, chapitre "Mémoire partagée") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/shared_memory/src/posix_shm_ping_pong.c) |


## Gestion des signaux

Cette sous-section contient des exemples de gestion des signaux pour la communication interprocessus en C. Vous trouverez ci-dessous la liste des fichiers sources avec des liens vers leur contenu.

| Fichier        | Description                                                    | Lien                                                                                                   |
|----------------|----------------------------------------------------------------|--------------------------------------------------------------------------------------------------------|
| `signal_01.c`  | Définit le nouveau gestionnaire du signal SIGINT               | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_01.c)  |
| `signal_02.c`  | Gère SIGALRM                                                   | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_02.c)  |
| `signal_03.c`  | Gère SIGALRM pour créer une horloge                            | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_03.c)  |
| `signal_04.c`  | Gère `SIGCHLD` (gestionnaire installé avant `fork()`) : le parent travaille jusqu'à la fin de son enfant, sans laisser de zombie                                                | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_04.c)  |
| `signal_05.c`  | Gère de nombreux signaux                                       | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_05.c)  |
| `signal_06.c`  | Gère des masques pour bloquer des signaux                      | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_06.c)  |
| `signal_07.c`  | Gère SIGUSR1                                                   | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_07.c)  |
| `signal_08a.c` | Gère SIGUSR1 sans masquer les autres signaux                   | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_08a.c) |
| `signal_08b.c` | Gère SIGUSR1 en masquant les autres signaux                    | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_08b.c) |
| `signal_08c.c` | Variante de `signal_08a/b` : gère SIGUSR1 et SIGUSR2 avec des gestionnaires distincts | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_08c.c) |
| `signal_09.c`  | Installe un gestionnaire de signal à 3 arguments, dont `siginfo_t` | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_09.c)  |
| `graceful_stop.c` | Un service qui termine l'étape en cours, sauvegarde son état et s'arrête sur SIGTERM ; rien n'est sauvegardé sur SIGKILL (cours, chapitre "Signaux", démonstration) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/graceful_stop.c) |
| `signal_kill_child.c` | Le parent envoie SIGUSR1 à son enfant avec `kill()` ; l'action par défaut tue l'enfant (cours, chapitre "Signaux") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_kill_child.c)  |
| `signal_sigsuspend.c` | Attend SIGUSR1 sans situation de compétition : `sigprocmask()` + `sigsuspend()` et un indicateur `volatile sig_atomic_t` (cours, chapitre "Signaux") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_sigsuspend.c)  |
| `daemon_double_fork.c` | Crée un démon par la technique du double fork et `setsid()` ; s'arrête sur SIGTERM ; un verrou sur le fichier PID interdit un second démon (cours, chapitre "Signaux", partie "Démons") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/daemon_double_fork.c)  |

## Gestion des minuteries

Cette sous-section contient des exemples de gestion des minuteries pour la communication interprocessus en C. Vous trouverez ci-dessous la liste des fichiers sources avec des liens vers leur contenu.

| Fichier        | Description                                                    | Lien                                                                                                   |
|----------------|----------------------------------------------------------------|--------------------------------------------------------------------------------------------------------|
| `linux_clock.c`  | Gère une minuterie POSIX pour créer une horloge (Linux uniquement : `timer_create()`, `SIGRTMIN` ; voir [signal_03.c](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_03.c))                 | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/timers/src/linux_clock.c)  |
| `macosx_clock.c`  | Gère une minuterie pour créer une horloge (voir [signal_03.c](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/signal/src/signal_03.c))                                                | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/timers/src/macosx_clock.c)  |
| `posix_timer_tick.c`  | Minuterie POSIX sur `CLOCK_MONOTONIC` notifiant SIGRTMIN : affiche `tick` après 1,02 s, puis toutes les 500 ms (Linux) (cours, chapitre "Signaux", partie "Minuteries POSIX") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/timers/src/posix_timer_tick.c)  |

## Sockets

Cette sous-section contient des exemples d'utilisation des sockets pour la communication réseau en C. Voici la liste des fichiers sources, avec un lien vers leur contenu. Les serveurs écoutent sur 127.0.0.1 : seuls les programmes de la même machine peuvent s'y connecter (`INADDR_ANY` les ouvrirait à tout le réseau).

| Fichier               | Description | Lien |
|-----------------------|-------------|------|
| `rotn_server.c` | Serveur TCP concurrent sur le port `PORT` (5001 par défaut) qui renvoie chaque ligne reçue brouillée par ROT3 ; s'arrête avec un message d'erreur si la socket ne peut pas être créée | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/rotn_server.c) |
| `test_sockets.c` | Ouvre 8 sockets (Unix/Internet, flux/datagramme/brut) et attend Ctrl-C, pour les observer avec `lsof -p <PID>` ; les sockets brutes nécessitent les droits root | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/test_sockets.c) |
| `testbind1.c` | Illustre la création et l'attachement d'une socket TCP/IP de type flux (port facultatif entre 1 et 65535) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/testbind1.c) |
| `testbind2.c` | Illustre la création et l'attachement d'une socket TCP/IP de type flux à un hôte donné (résolu avec `getaddrinfo()`, port 5001) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/testbind2.c) |
| `resolve_name.c` | Illustre la résolution d'un nom d'hôte en son ou ses adresses IP avec `getaddrinfo()` (anciennement `testgethostbyname.c` : `gethostbyname()` est obsolète) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/resolve_name.c) |
| `echo_server_iterative.c` | Exemple fil rouge : serveur d'écho TCP itératif sur le port 5001 (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_server_iterative.c) |
| `echo_server_concurrent.c` | Exemple fil rouge : serveur d'écho TCP concurrent (un enfant par client, enfants récupérés à la réception de SIGCHLD) (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_server_concurrent.c) |
| `echo_server_poll.c` | Serveur d'écho TCP qui sert tous ses clients dans un seul processus avec `poll()` et des sockets non bloquantes : un client qui ne lit pas ne retarde pas les autres (cours, chapitre "Multiplexage des entrées/sorties") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_server_poll.c) |
| `echo_client.c` | Exemple fil rouge : client TCP du serveur d'écho, relit exactement le nombre d'octets envoyés (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/echo_client.c) |
| `udp_echo_server.c` | Exemple fil rouge : récepteur d'écho UDP sur le port 5001 (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/udp_echo_server.c) |
| `udp_echo_client.c` | Exemple fil rouge : émetteur UDP qui envoie un datagramme et affiche son écho (cours, chapitre "Sockets") | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/sockets/src/udp_echo_client.c) |

## Messages IPC/System V

Cette sous-section contient des exemples d'utilisation des files de messages IPC/System V pour la communication interprocessus en C. Vous trouverez ci-dessous la liste des fichiers sources avec des liens vers leur contenu.

| Fichier           | Description                                          | Lien                                                                                                             |
|-------------------|------------------------------------------------------|------------------------------------------------------------------------------------------------------------------|
| `message.c`       | Crée et affiche des messages (utilisé par tous les programmes) | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/unix_messages/src/message.c)       |
| `test_message.c`  | Teste les fonctions de création et d'affichage des messages | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/unix_messages/src/test_message.c)  |
| `unix_msg_recv.c` | Reçoit un message par une file System V ; `-r` supprime ensuite la file (`msgctl(IPC_RMID)`)     | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/unix_messages/src/unix_msg_recv.c) |
| `unix_msg_send.c` | Envoie un message (au plus 1023 caractères) par une file System V (créée si nécessaire)        | [Voir](https://github.com/alainlebret/os/blob/master/exemplier/interprocess/unix_messages/src/unix_msg_send.c) |
