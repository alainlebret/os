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
#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE 1 /* O_NOFOLLOW with macOS */
#include <stdio.h>     /* perror(), snprintf() */
#include <stdlib.h>    /* exit() */
#include <string.h>    /* strlen() */
#include <unistd.h>    /* fork(), setsid(), chdir(), dup2(), _exit() */
#include <fcntl.h>     /* open(), fcntl() */
#include <signal.h>    /* sigaction(), sigprocmask() */
#include <time.h>      /* time() */
#include <sys/select.h> /* pselect() */
#include <sys/types.h> /* pid_t */
#include <sys/stat.h>  /* umask() */

/**
 * @file daemon_double_fork.c
 * @brief Creates a daemon using the double fork technique.
 *
 * Course "Operating Systems", chapter "Signaux", part "Démons", slides
 * "Exemple de création d'un démon" and "Après le double fork".
 *
 * 1. first fork(): the initial parent exits; the child is not a group leader;
 * 2. setsid(): the child creates a new session, without controlling terminal;
 * 3. second fork(): the grandchild is not a session leader and can never
 *    reacquire a controlling terminal.
 *
 * The daemon then goes to "/", sets its umask, writes its PID in a file and
 * redirects the standard descriptors to /dev/null. It appends a line to a log
 * file every 5 seconds and stops cleanly on SIGTERM.
 *
 * Only one daemon at a time: it keeps a lock on the PID file during its whole
 * life, and the kernel releases the lock when the process ends, even after a
 * kill -9. A second launch finds the file locked and gives up.
 *
 * The PID file is written in /tmp so that the example runs without
 * privileges (a real daemon uses /run on Linux, /var/run elsewhere). Anybody
 * can write in /tmp and these names are predictable: O_NOFOLLOW refuses a
 * symbolic link planted there to make the daemon write into another file.
 * Today, systemd (Linux) or launchd (macOS) start services without any
 * double fork.
 *
 * \code{.bash}
 *   $ ./daemon_double_fork
 *   $ cat /tmp/daemon_double_fork.pid
 *   $ ps -o pid,ppid,pgid,sess,tty,comm -p $(cat /tmp/daemon_double_fork.pid)
 *   $ tail /tmp/daemon_double_fork.log
 *   $ kill $(cat /tmp/daemon_double_fork.pid)
 * \endcode
 */

#define PID_FILE "/tmp/daemon_double_fork.pid"
#define LOG_FILE "/tmp/daemon_double_fork.log"
#define PERIOD   5

static volatile sig_atomic_t stop = 0;

/**
 * @brief Handler of SIGTERM: asks the daemon to stop.
 * @param sig Number of the received signal.
 */
static void handle_sigterm(int sig) {
    (void) sig;
    stop = 1;
}

/**
 * @brief Displays the error message (perror), then exits.
 */
static void fail(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

/**
 * @brief Detaches the process from its terminal (double fork).
 */
static void become_daemon(void) {
    pid_t pid = fork();

    if (pid < 0)
        fail("fork");
    if (pid > 0)
        _exit(EXIT_SUCCESS);  /* initial parent: end */

    if (setsid() == -1)       /* new session */
        fail("setsid");

    pid = fork();
    if (pid < 0)
        fail("fork");
    if (pid > 0)
        _exit(EXIT_SUCCESS);  /* first child: end */

    /* beginning of the daemon */
    if (chdir("/") == -1)     /* do not block the unmounting of a filesystem */
        fail("chdir");
    umask(0);                 /* control the rights of created files */
}

/**
 * @brief Redirects the standard descriptors to /dev/null. Called last: until
 * then, the error messages are still displayed on the terminal.
 */
static void redirect_standard_descriptors(void) {
    int fd = open("/dev/null", O_RDWR);

    if (fd == -1)
        fail("/dev/null");
    dup2(fd, STDIN_FILENO);
    dup2(fd, STDOUT_FILENO);
    dup2(fd, STDERR_FILENO);
    if (fd > STDERR_FILENO)
        close(fd);
}

/**
 * @brief Locks PID_FILE and writes the PID of the daemon in it. The file stays
 * open (and locked) until the end of the process. Exits on error, or if
 * another daemon holds the lock.
 */
static void write_pid_file(void) {
    struct flock lock = { .l_type = F_WRLCK, .l_whence = SEEK_SET };
    char line[32];
    /* No O_TRUNC: the file may belong to a running daemon */
    int fd = open(PID_FILE, O_WRONLY | O_CREAT | O_NOFOLLOW, 0644);

    if (fd == -1)
        fail(PID_FILE);
    if (fcntl(fd, F_SETLK, &lock) == -1) {
        fprintf(stderr, "Daemon already running (see %s)\n", PID_FILE);
        exit(EXIT_FAILURE);
    }
    snprintf(line, sizeof(line), "%ld\n", (long) getpid());
    if (ftruncate(fd, 0) == -1 || write(fd, line, strlen(line)) == -1)
        fail(PID_FILE);
}

int main(void) {
    struct sigaction sa;
    sigset_t mask, old_mask;
    char line[64];
    int log_fd;

    become_daemon();

    /* SIGTERM is only received inside pselect(): no signal is lost between the
       test of stop and the wait */
    sigemptyset(&mask);
    sigaddset(&mask, SIGTERM);
    if (sigprocmask(SIG_BLOCK, &mask, &old_mask) == -1)
        fail("sigprocmask");

    /* Handler first: a SIGTERM sent as soon as the PID file exists is caught,
       and the PID file is removed */
    sa.sa_handler = handle_sigterm;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGTERM, &sa, NULL) == -1)
        fail("sigaction");

    write_pid_file();

    log_fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND | O_NOFOLLOW, 0644);
    if (log_fd == -1)
        fail(LOG_FILE);

    redirect_standard_descriptors();

    /* Service loop: pselect() waits for PERIOD seconds, with the old mask, and
       SIGTERM interrupts it */
    while (!stop) {
        struct timespec period = { .tv_sec = PERIOD, .tv_nsec = 0 };

        snprintf(line, sizeof(line), "daemon %ld alive at %ld\n",
                 (long) getpid(), (long) time(NULL));
        if (write(log_fd, line, strlen(line)) == -1)
            break;
        pselect(0, NULL, NULL, NULL, &period, &old_mask);
    }

    snprintf(line, sizeof(line), "daemon %ld stopped\n", (long) getpid());
    if (write(log_fd, line, strlen(line)) == -1) {
        /* nothing to do: the daemon stops anyway */
    }
    close(log_fd);
    unlink(PID_FILE);         /* the lock is released when the process ends */

    return EXIT_SUCCESS;
}
