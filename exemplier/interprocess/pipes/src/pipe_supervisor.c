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
 * @brief A supervisor: runs a command in a child process, captures its
 * standard output through a pipe and stops it if it takes too long.
 *
 * Usage: ./bin/pipe_supervisor SECONDS command [arguments...]
 *        ./bin/pipe_supervisor            (demonstration: four commands)
 *
 * Things to observe:
 * - the child redirects its standard output to the pipe with dup2(), then
 *   closes both ends; the parent closes the write end, otherwise it would
 *   never get the end of file;
 * - the time limit is a deadline on the CLOCK_MONOTONIC clock, which poll()
 *   respects even if the command writes nothing and never closes its output.
 *   A blocking read(), even interrupted by alarm(), does not guarantee it:
 *   if the read starts again after EINTR, the parent stays blocked;
 * - the child creates its own process group (setpgid()): at the deadline,
 *   kill(-pid, SIGKILL) also kills the processes it started, which could
 *   keep the pipe open;
 * - output beyond the buffer is read and discarded: a talkative child does
 *   not stay blocked on a full pipe;
 * - the child's termination status is decoded with WIFEXITED() and
 *   WIFSIGNALED(); as in the shell, 127 means a command that was not found.
 */

#define BUFFER_SIZE 256

/* Result of supervising one command. */
struct outcome {
    bool timed_out;          /* stopped by the supervisor at the deadline */
    int status;              /* termination status from waitpid() */
    char output[BUFFER_SIZE];/* start of the standard output, ends with '\0' */
    bool truncated;          /* the output did not fit in the buffer */
};

/* Milliseconds elapsed since an arbitrary but fixed origin. */
static long long now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

/* Runs argv[0] (searched in PATH) with its standard output in the pipe. */
static void run_child(int pipe_fd[2], char *argv[])
{
    setpgid(0, 0); /* its own group: see kill(-pid, ...) in the parent */
    if (dup2(pipe_fd[1], STDOUT_FILENO) == -1) {
        perror("dup2");
        _exit(127);
    }
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    execvp(argv[0], argv);
    perror(argv[0]); /* execvp() returns only on failure */
    _exit(127);
}

/*
 * Reads the pipe until the end of file or the deadline. Returns 0 at the end
 * of file, 1 if the deadline is reached, -1 on error.
 */
static int read_until(int fd, long long deadline, struct outcome *out)
{
    size_t used = 0;
    char scratch[BUFFER_SIZE]; /* receives what does not fit in the buffer */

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
            continue; /* poll() timed out: the loop detects the deadline */
        }
        /* POLLIN, or POLLHUP when the writer has closed: read() decides. */
        char *dest = scratch;
        size_t room = sizeof scratch;
        if (used + 1 < sizeof out->output) {
            dest = out->output + used;
            room = sizeof out->output - 1 - used;
        }
        ssize_t n = read(fd, dest, room);
        if (n == 0) {
            out->output[used] = '\0';
            return 0; /* end of file: no writer left */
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

/* Waits for the child; at the deadline, kills its group. Returns 0 or -1. */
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
            kill(-pid, SIGKILL); /* the whole group of the child */
            while (waitpid(pid, &out->status, 0) == -1 && errno == EINTR) {
            }
            return 0;
        }
        nanosleep(&pause, NULL); /* output closed, child still running */
    }
}

/* Supervises argv for at most seconds seconds. Returns 0 or -1. */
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
    setpgid(pid, pid); /* same call as in the child: no race condition */
    close(pipe_fd[1]);

    long long deadline = now_ms() + 1000LL * seconds;
    int r = read_until(pipe_fd[0], deadline, out);
    close(pipe_fd[0]);
    if (r == 0) {
        return wait_until(pid, deadline, out); /* output closed: wait */
    }
    /*
     * Deadline (r == 1) or error (r == -1) before the end of file: a
     * process of the group keeps the pipe open, maybe a grandchild while the
     * child has already ended. Kill the whole group, then wait for the child.
     */
    out->timed_out = (r == 1);
    kill(-pid, SIGKILL);
    while (waitpid(pid, &out->status, 0) == -1 && errno == EINTR) {
    }
    return r == 1 ? 0 : -1;
}

/* Prints the result; returns true if the command succeeded. */
static bool report(const char *name, const struct outcome *out)
{
    printf("%s: ", name);
    if (out->timed_out) {
        printf("stopped after the time limit");
    } else if (WIFEXITED(out->status)) {
        printf("exit code %d", WEXITSTATUS(out->status));
    } else if (WIFSIGNALED(out->status)) {
        printf("killed by signal %d (%s)", WTERMSIG(out->status),
               strsignal(WTERMSIG(out->status)));
    }
    if (out->output[0] != '\0') {
        size_t len = strcspn(out->output, "\n"); /* first line only */
        bool more = out->truncated
                    || (out->output[len] == '\n' && out->output[len + 1] != '\0');
        printf(", output: \"%.*s\"%s", (int)len, out->output, more ? " (...)" : "");
    }
    printf("\n");
    return !out->timed_out && WIFEXITED(out->status)
           && WEXITSTATUS(out->status) == 0;
}

/*
 * Four cases, each with its expected result: a success, a command that
 * takes too long, a failure, and a command that ends but leaves a
 * background process keeping the pipe open.
 */
static int demo(void)
{
    char *ok[] = { "sh", "-c", "echo TOKEN=bravo", NULL };
    char *slow[] = { "sh", "-c", "sleep 30; echo too late", NULL };
    char *fails[] = { "sh", "-c", "echo error; exit 3", NULL };
    char *orphan[] = { "sh", "-c", "echo started; sleep 30 &", NULL };
    struct outcome out;
    bool expected = true;
    long long start = now_ms();

    if (supervise(ok, 2, &out) == -1) {
        return EXIT_FAILURE;
    }
    expected &= report("success", &out);

    if (supervise(slow, 1, &out) == -1) {
        return EXIT_FAILURE;
    }
    report("slow", &out);
    expected &= out.timed_out;

    if (supervise(fails, 2, &out) == -1) {
        return EXIT_FAILURE;
    }
    expected &= !report("failure", &out)
                && WIFEXITED(out.status) && WEXITSTATUS(out.status) == 3;

    if (supervise(orphan, 1, &out) == -1) {
        return EXIT_FAILURE;
    }
    report("background", &out);
    expected &= out.timed_out;

    printf("total time: %.1f s (two time limits of 1 s)\n",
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
        fprintf(stderr, "Usage: %s SECONDS command [arguments...]\n", argv[0]);
        return EXIT_FAILURE;
    }
    struct outcome out;
    if (supervise(argv + 2, (int)seconds, &out) == -1) {
        return EXIT_FAILURE;
    }
    return report(argv[2], &out) ? EXIT_SUCCESS : EXIT_FAILURE;
}
