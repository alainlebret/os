/*
 * Unix System Programming Examples / Exemplier de programmation système Unix
 *
 * Copyright (C) 1995-2026 Alain Lebret
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define _POSIX_C_SOURCE 200809L /* poll(), kill(), strsignal(), nanosleep() */
#include <errno.h>
#include <poll.h>      /* poll() */
#include <signal.h>    /* kill(), SIGKILL */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>    /* strsignal() */
#include <sys/types.h>
#include <sys/wait.h>  /* waitpid() */
#include <time.h>      /* clock_gettime(), nanosleep() */
#include <unistd.h>    /* fork(), pipe(), dup2(), execvp(), setpgid() */

/**
 * @file pipe_supervisor.c
 *
 * @brief Un superviseur : lance une commande dans un processus enfant,
 * capture sa sortie standard par un tube et l'arrête si elle dépasse un délai.
 *
 * Usage : ./bin/pipe_supervisor SECONDES commande [arguments...]
 *         ./bin/pipe_supervisor            (démonstration : trois commandes)
 *
 * Points à observer :
 * - l'enfant redirige sa sortie standard vers le tube avec dup2(), puis
 *   ferme les deux extrémités ; le parent ferme l'extrémité d'écriture, sans
 *   quoi il n'obtiendrait jamais la fin de fichier ;
 * - le délai est une échéance sur l'horloge CLOCK_MONOTONIC, que poll()
 *   respecte même si la commande n'écrit rien et ne ferme jamais sa sortie.
 *   Un read() bloquant, même interrompu par alarm(), ne le garantit pas : si
 *   la lecture reprend après EINTR, le parent reste bloqué ;
 * - l'enfant crée son propre groupe de processus (setpgid()) : à l'échéance,
 *   kill(-pid, SIGKILL) tue aussi les processus qu'il a lancés, qui
 *   pourraient garder le tube ouvert ;
 * - la sortie au-delà de la mémoire tampon est lue puis ignorée : un enfant
 *   bavard ne reste pas bloqué sur un tube plein ;
 * - l'état de l'enfant est décodé avec WIFEXITED() et WIFSIGNALED() ;
 *   127 signale, comme dans le shell, une commande introuvable.
 */

#define BUFFER_SIZE 256

/* Résultat de la supervision d'une commande. */
struct outcome {
    bool timed_out;          /* arrêtée par le superviseur à l'échéance */
    int status;              /* état renvoyé par waitpid() */
    char output[BUFFER_SIZE];/* début de la sortie standard, terminé par '\0' */
    bool truncated;          /* la sortie dépassait la mémoire tampon */
};

/* Millisecondes écoulées depuis une origine arbitraire mais fixe. */
static long long now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

/* Lance argv[0] (cherché dans PATH) avec sa sortie standard dans le tube. */
static void run_child(int pipe_fd[2], char *argv[])
{
    setpgid(0, 0); /* son propre groupe : voir kill(-pid, ...) dans le parent */
    if (dup2(pipe_fd[1], STDOUT_FILENO) == -1) {
        perror("dup2");
        _exit(127);
    }
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    execvp(argv[0], argv);
    perror(argv[0]); /* execvp() ne revient qu'en cas d'échec */
    _exit(127);
}

/*
 * Lit le tube jusqu'à la fin de fichier ou jusqu'à l'échéance. Renvoie 0 à la
 * fin de fichier, 1 si l'échéance est atteinte, -1 en cas d'erreur.
 */
static int read_until(int fd, long long deadline, struct outcome *out)
{
    size_t used = 0;
    char scratch[BUFFER_SIZE]; /* reçoit ce qui dépasse la mémoire tampon */

    for (;;) {
        long long left = deadline - now_ms();
        if (left <= 0) {
            out->output[used] = '\0';
            return 1;
        }
        struct pollfd p = { .fd = fd, .events = POLLIN };
        int ready = poll(&p, 1, (int)left);
        if (ready == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("poll");
            out->output[used] = '\0';
            return -1;
        }
        if (ready == 0) {
            continue; /* délai de poll() écoulé : la boucle constate l'échéance */
        }
        /* POLLIN, ou POLLHUP quand l'écrivain a fermé : read() tranche. */
        char *dest = scratch;
        size_t room = sizeof scratch;
        if (used + 1 < sizeof out->output) {
            dest = out->output + used;
            room = sizeof out->output - 1 - used;
        }
        ssize_t n = read(fd, dest, room);
        if (n == 0) {
            out->output[used] = '\0';
            return 0; /* fin de fichier : plus aucun écrivain */
        }
        if (n == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            out->output[used] = '\0';
            return -1;
        }
        if (dest == scratch) {
            out->truncated = true;
        } else {
            used += (size_t)n;
        }
    }
}

/* Attend l'enfant ; à l'échéance, tue son groupe. Renvoie 0, ou -1. */
static int wait_until(pid_t pid, long long deadline, struct outcome *out)
{
    const struct timespec pause = { .tv_sec = 0, .tv_nsec = 10 * 1000000 };

    for (;;) {
        pid_t w = waitpid(pid, &out->status, WNOHANG);
        if (w == pid) {
            return 0;
        }
        if (w == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("waitpid");
            return -1;
        }
        if (now_ms() >= deadline) {
            out->timed_out = true;
            kill(-pid, SIGKILL); /* tout le groupe de l'enfant */
            while (waitpid(pid, &out->status, 0) == -1 && errno == EINTR) {
            }
            return 0;
        }
        nanosleep(&pause, NULL); /* l'enfant a fermé sa sortie mais vit encore */
    }
}

/* Supervise argv pendant au plus seconds secondes. Renvoie 0, ou -1. */
static int supervise(char *argv[], int seconds, struct outcome *out)
{
    int pipe_fd[2];
    memset(out, 0, sizeof *out);

    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        return -1;
    }
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return -1;
    }
    if (pid == 0) {
        run_child(pipe_fd, argv);
    }
    setpgid(pid, pid); /* même appel que l'enfant : pas de course */
    close(pipe_fd[1]);

    long long deadline = now_ms() + 1000LL * seconds;
    int r = read_until(pipe_fd[0], deadline, out);
    close(pipe_fd[0]);
    if (r == 0) {
        return wait_until(pid, deadline, out); /* sortie fermée : attendre la fin */
    }
    /*
     * Échéance (r == 1) ou erreur (r == -1) avant la fin de fichier : un
     * processus du groupe garde le tube ouvert, peut-être un petit-enfant alors
     * que l'enfant a déjà fini. Tuer tout le groupe, puis attendre l'enfant.
     */
    out->timed_out = (r == 1);
    kill(-pid, SIGKILL);
    while (waitpid(pid, &out->status, 0) == -1 && errno == EINTR) {
    }
    return r == 1 ? 0 : -1;
}

/* Affiche le résultat ; renvoie true si la commande a réussi. */
static bool report(const char *name, const struct outcome *out)
{
    printf("%s : ", name);
    if (out->timed_out) {
        printf("arrêtée après le délai");
    } else if (WIFEXITED(out->status)) {
        printf("code de sortie %d", WEXITSTATUS(out->status));
    } else if (WIFSIGNALED(out->status)) {
        printf("tuée par le signal %d (%s)", WTERMSIG(out->status),
               strsignal(WTERMSIG(out->status)));
    }
    if (out->output[0] != '\0') {
        size_t len = strcspn(out->output, "\n"); /* la première ligne seulement */
        bool more = out->truncated
                    || (out->output[len] == '\n' && out->output[len + 1] != '\0');
        printf(", sortie : \"%.*s\"%s", (int)len, out->output, more ? " (...)" : "");
    }
    printf("\n");
    return !out->timed_out && WIFEXITED(out->status)
           && WEXITSTATUS(out->status) == 0;
}

/*
 * Quatre cas, chacun avec le résultat attendu : une réussite, une commande
 * trop longue, un échec, et une commande qui finit en laissant un processus
 * en arrière-plan garder le tube ouvert.
 */
static int demo(void)
{
    char *ok[] = { "sh", "-c", "echo TOKEN=bravo", NULL };
    char *slow[] = { "sh", "-c", "sleep 30; echo trop tard", NULL };
    char *fails[] = { "sh", "-c", "echo erreur; exit 3", NULL };
    char *orphan[] = { "sh", "-c", "echo lancé; sleep 30 &", NULL };
    struct outcome out;
    bool expected = true;
    long long start = now_ms();

    if (supervise(ok, 2, &out) == -1) {
        return EXIT_FAILURE;
    }
    expected &= report("réussite", &out);

    if (supervise(slow, 1, &out) == -1) {
        return EXIT_FAILURE;
    }
    report("lente", &out);
    expected &= out.timed_out;

    if (supervise(fails, 2, &out) == -1) {
        return EXIT_FAILURE;
    }
    expected &= !report("échec", &out)
                && WIFEXITED(out.status) && WEXITSTATUS(out.status) == 3;

    if (supervise(orphan, 1, &out) == -1) {
        return EXIT_FAILURE;
    }
    report("arrière-plan", &out);
    expected &= out.timed_out;

    printf("durée totale : %.1f s (deux délais de 1 s)\n",
           (double)(now_ms() - start) / 1000.0);
    return expected ? EXIT_SUCCESS : EXIT_FAILURE;
}

int main(int argc, char *argv[])
{
    if (argc == 1) {
        return demo();
    }
    char *end;
    long seconds = strtol(argv[1], &end, 10);
    if (argc < 3 || *end != '\0' || seconds < 1 || seconds > 3600) {
        fprintf(stderr, "Usage : %s SECONDES commande [arguments...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    struct outcome out;
    if (supervise(argv + 2, (int)seconds, &out) == -1) {
        return EXIT_FAILURE;
    }
    return report(argv[2], &out) ? EXIT_SUCCESS : EXIT_FAILURE;
}
