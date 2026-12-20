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
#define _DARWIN_C_SOURCE 1 /* INADDR_LOOPBACK with macOS */
#include <stdio.h>      /* perror() */
#include <stdlib.h>     /* exit() */
#include <string.h>     /* memset() */
#include <errno.h>      /* errno */
#include <signal.h>     /* sigaction(), signal(), SIGCHLD, SIGPIPE */
#include <stdint.h>     /* uint16_t */
#include <unistd.h>     /* read(), write(), close(), fork() */
#include <arpa/inet.h>  /* htons(), htonl() */
#include <netinet/in.h> /* struct sockaddr_in, INADDR_LOOPBACK */
#include <sys/socket.h> /* socket(), bind(), listen(), accept(), setsockopt() */
#include <sys/wait.h>   /* waitpid(), WNOHANG */

/**
 * @file echo_server_concurrent.c
 * @brief Running example: concurrent TCP echo server on port 5001, one
 * child process per client.
 *
 * Course, chapter "Sockets", slides "Complément -- servir plusieurs
 * clients avec fork()" and "Complément -- répartir les descripteurs après
 * fork()".
 *
 * The parent only accepts connections; each client is
 * served by a child process.
 *
 * Key points:
 *   - the child closes the listening socket, the parent closes the
 *     communication socket; otherwise the connection would not be closed
 *     when the client leaves;
 *   - the children are reaped in a SIGCHLD handler, with waitpid(-1, NULL,
 *     WNOHANG) in a loop, otherwise they would remain zombies;
 *   - SA_RESTART restarts accept() interrupted by the signal.
 * The port can be changed at compile time: -DPORT=5002.
 *
 * \code{.bash}
 *   $ ./echo_server_concurrent &
 *   $ nc 127.0.0.1 5001        # several clients at the same time
 *   hello
 *   hello
 * \endcode
 */

#ifndef PORT
#define PORT 5001
#endif

/**
 * @brief Displays the error message (perror), then exits.
 */
void fail(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

/**
 * @brief Writes the n bytes of buf.
 * @return n, or -1 on error.
 */
ssize_t send_all(int fd, const char *buf, size_t n) {
    size_t done = 0;
    while (done < n) {
        ssize_t r = write(fd, buf + done, n - done);
        if (r == -1) {
            return -1;
        }
        done += r;
    }
    return done;
}

/**
 * @brief Sends back to the client everything it sends, until it closes
 * the connection.
 */
void serve(int conn) {
    char buf[512];
    ssize_t n;
    while ((n = read(conn, buf, sizeof buf)) > 0) {
        if (send_all(conn, buf, n) == -1) {
            break;             /* client left */
        }
    }
}

/**
 * @brief Creates the listening socket; exits on error.
 */
int create_listener(uint16_t port) {
    struct sockaddr_in addr;
    int enabled = 1;
    int listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == -1) {
        fail("socket");
    }
    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR,
                   &enabled, sizeof enabled) == -1) {
        fail("setsockopt");
    }
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    /* 127.0.0.1: only the programs of this machine can reach the server.
       INADDR_ANY would accept the whole network, on all the interfaces */
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(listener, (struct sockaddr *) &addr, sizeof addr) == -1) {
        fail("bind");
    }
    if (listen(listener, 10) == -1) {
        fail("listen");
    }
    return listener;
}

/**
 * @brief SIGCHLD handler: reaps every finished child.
 */
void on_sigchld(int sig) {
    int saved_errno = errno;   /* waitpid() modifies errno */
    (void) sig;
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        ;                      /* each finished child */
    }
    errno = saved_errno;
}

int main(void) {
    struct sigaction sa;

    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;      /* restart accept() */
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        fail("sigaction");
    }
    signal(SIGPIPE, SIG_IGN);      /* EPIPE */

    int listener = create_listener(PORT);
    for (;;) {
        int conn = accept(listener, NULL, NULL);
        if (conn == -1) {
            if (errno != EINTR) {  /* EINTR: interrupted by SIGCHLD, not an error */
                perror("accept");
            }
            continue;
        }
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
        } else if (pid == 0) {     /* child */
            close(listener);       /* does not accept */
            serve(conn);
            close(conn);
            _exit(EXIT_SUCCESS);   /* copied stdio buffers not flushed */
        }
        close(conn);               /* parent */
    }
}
