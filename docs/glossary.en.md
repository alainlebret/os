# English-French glossary

The course slides and handbook are in French; the example code, its comments, the `man` pages and the system messages are in English. This glossary links the two. The last column gives a manual page where the term appears (for example, `man 2 fork`).

## Processes

| English | French | Manual page |
|---|---|---|
| system call | appel système | `syscalls(2)` |
| kernel mode, user mode | mode noyau, mode utilisateur |  |
| wrapper function | fonction enveloppe | `syscalls(2)` |
| program, process | programme, processus |  |
| child, parent | enfant, parent | `fork(2)` |
| process ID (PID), parent process ID (PPID) | identifiant de processus (PID), du parent (PPID) | `getpid(2)` |
| termination status (`wstatus`) | état de terminaison | `wait(2)` |
| exit status, exit code | code de sortie | `exit(3)`, `_exit(2)` |
| zombie, orphan | zombie, orphelin | `wait(2)` (zombie) |
| scheduler | ordonnanceur | `sched(7)` |
| ready, running, blocked | prêt, élu, bloqué |  |
| time slice, time quantum | quantum | `sched(7)` |
| context switch | commutation de contexte |  |
| process control block (PCB) | bloc de contrôle de processus |  |
| core | coeur |  |
| copy-on-write | copie à l'écriture | `fork(2)` |

## Files and descriptors

| English | French | Manual page |
|---|---|---|
| file descriptor | descripteur de fichier | `open(2)` |
| open file description | description de fichier ouvert | `open(2)` |
| file offset | position courante | `lseek(2)` |
| inode | i-noeud | `inode(7)` |
| buffer | tampon | `setvbuf(3)` |
| redirection | redirection | `bash(1)` |

## Signals

| English | French | Manual page |
|---|---|---|
| signal handler | gestionnaire de signal | `sigaction(2)` |
| block a signal | bloquer un signal | `sigprocmask(2)` |
| signal mask | masque de signaux | `sigprocmask(2)` |
| pending signal | signal pendant | `signal(7)` |
| signal disposition | action associée à un signal | `signal(7)` |

## Interprocess communication

| English | French | Manual page |
|---|---|---|
| pipe, named pipe (FIFO) | tube, tube nommé | `pipe(7)`, `fifo(7)` |
| message queue | file de messages | `mq_overview(7)` |
| shared memory | mémoire partagée | `shm_overview(7)` |
| memory mapping | projection en mémoire | `mmap(2)` |
| address space | espace d'adressage |  |
| page | page | `sysconf(3)` |
| I/O multiplexing | multiplexage des entrées-sorties | `select(2)` |

## Threads and synchronization

| English | French | Manual page |
|---|---|---|
| thread | thread | `pthreads(7)` |
| race condition | situation de compétition |  |
| critical section | section critique |  |
| mutual exclusion, lock (mutex) | exclusion mutuelle, verrou | `pthread_mutex_lock(3p)` |
| semaphore | sémaphore | `sem_overview(7)` |
| condition variable | variable de condition | `pthread_cond_wait(3p)` |
| deadlock | interblocage |  |
| busy waiting | attente active |  |

## Sockets

| English | French | Manual page |
|---|---|---|
| socket, address, port | socket, adresse, port | `socket(7)`, `ip(7)` |
| iterative server, concurrent server | serveur itératif, serveur concurrent |  |
