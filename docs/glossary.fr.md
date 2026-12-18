# Glossaire français-anglais

Les diaporamas et le manuel du cours sont en français ; le code des exemples, ses commentaires, les pages `man` et les messages du système sont en anglais. Ce glossaire fait le lien entre les deux. La dernière colonne indique une page de manuel où le terme apparaît (`man 2 fork`, par exemple).

## Processus

| Français | Anglais | Page de manuel |
|---|---|---|
| appel système | system call | `syscalls(2)` |
| mode noyau, mode utilisateur | kernel mode, user mode |  |
| fonction enveloppe | wrapper function | `syscalls(2)` |
| programme, processus | program, process |  |
| enfant, parent | child, parent | `fork(2)` |
| identifiant de processus (PID), du parent (PPID) | process ID (PID), parent process ID (PPID) | `getpid(2)` |
| état de terminaison | termination status (`wstatus`) | `wait(2)` |
| code de sortie | exit status, exit code | `exit(3)`, `_exit(2)` |
| zombie, orphelin | zombie, orphan | `wait(2)` (zombie) |
| ordonnanceur | scheduler | `sched(7)` |
| prêt, élu, bloqué | ready, running, blocked |  |
| quantum | time slice, time quantum | `sched(7)` |
| commutation de contexte | context switch |  |
| bloc de contrôle de processus | process control block (PCB) |  |
| coeur | core |  |
| copie à l'écriture | copy-on-write | `fork(2)` |

## Fichiers et descripteurs

| Français | Anglais | Page de manuel |
|---|---|---|
| descripteur de fichier | file descriptor | `open(2)` |
| description de fichier ouvert | open file description | `open(2)` |
| position courante | file offset | `lseek(2)` |
| i-noeud | inode | `inode(7)` |
| tampon | buffer | `setvbuf(3)` |
| redirection | redirection | `bash(1)` |

## Signaux

| Français | Anglais | Page de manuel |
|---|---|---|
| gestionnaire de signal | signal handler | `sigaction(2)` |
| bloquer un signal | block a signal | `sigprocmask(2)` |
| masque de signaux | signal mask | `sigprocmask(2)` |
| signal pendant | pending signal | `signal(7)` |
| action associée à un signal | signal disposition | `signal(7)` |

## Communication entre processus

| Français | Anglais | Page de manuel |
|---|---|---|
| tube, tube nommé | pipe, named pipe (FIFO) | `pipe(7)`, `fifo(7)` |
| file de messages | message queue | `mq_overview(7)` |
| mémoire partagée | shared memory | `shm_overview(7)` |
| projection en mémoire | memory mapping | `mmap(2)` |
| espace d'adressage | address space |  |
| page | page | `sysconf(3)` |
| multiplexage des entrées-sorties | I/O multiplexing | `select(2)` |

## Threads et synchronisation

| Français | Anglais | Page de manuel |
|---|---|---|
| thread | thread | `pthreads(7)` |
| situation de compétition | race condition |  |
| section critique | critical section |  |
| exclusion mutuelle, verrou | mutual exclusion, lock (mutex) | `pthread_mutex_lock(3p)` |
| sémaphore | semaphore | `sem_overview(7)` |
| variable de condition | condition variable | `pthread_cond_wait(3p)` |
| interblocage | deadlock |  |
| attente active | busy waiting |  |

## Sockets

| Français | Anglais | Page de manuel |
|---|---|---|
| socket, adresse, port | socket, address, port | `socket(7)`, `ip(7)` |
| serveur itératif, serveur concurrent | iterative server, concurrent server |  |
