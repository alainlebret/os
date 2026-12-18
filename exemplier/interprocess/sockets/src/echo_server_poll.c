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
#include <stdio.h>      /* printf(), perror() */
#include <stdlib.h>     /* exit() */
#include <string.h>     /* memset() */
#include <errno.h>      /* errno, EINTR */
#include <poll.h>       /* poll(), struct pollfd, POLLIN, POLLHUP */
#include <signal.h>     /* signal(), SIGPIPE */
#include <stdint.h>     /* uint16_t */
#include <unistd.h>     /* read(), write(), close() */
#include <arpa/inet.h>  /* htons(), htonl() */
#include <netinet/in.h> /* struct sockaddr_in, INADDR_ANY */
#include <sys/socket.h> /* socket(), bind(), listen(), accept(), setsockopt() */

/**
 * @file echo_server_poll.c
 * @brief TCP echo server on port 5001 multiplexing all its clients with
 * poll(), in a single process.
 *
 * Course, chapter "Multiplexage des entrées/sorties", applied to the
 * sockets of chapter "Sockets".
 *
 * Element 0 of the pollfd array is the listening socket: it is ready for
 * reading when a connection waits for accept(). The other elements are the
 * communication sockets: ready when the client has sent data, or closed.
 *
 * Key points:
 *   - no process to create nor to reap;
 *   - but a long processing blocks all the clients;
 *   - a client at EOF is removed from the array (the last element takes
 *     its place, hence i-- to examine it).
 * The port can be changed at compile time: -DPORT=5002.
 *
 * \code{.bash}
 *   $ ./echo_server_poll &
 *   $ nc 127.0.0.1 5001        # several clients at the same time
 *   hello
 *   hello
 * \endcode
 */

#ifndef PORT
#define PORT 5001
#endif

#define MAX 64                  /* listening socket + 63 clients */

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
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(listener, (struct sockaddr *) &addr, sizeof addr) == -1) {
        fail("bind");
    }
    if (listen(listener, 10) == -1) {
        fail("listen");
    }
    return listener;
}

/**
 * @brief Adds the communication socket conn to the array (closes it if the
 * array is full or if accept() failed).
 */
void add_client(struct pollfd fds[], int *nb, int conn) {
    if (conn == -1) {
        return;
    }
    if (*nb == MAX) {
        close(conn);            /* too many clients */
        return;
    }
    fds[*nb].fd = conn;
    fds[*nb].events = POLLIN;
    fds[*nb].revents = 0;
    (*nb)++;
}

/**
 * @brief Closes the socket of element i and replaces it by the last one.
 */
void remove_client(struct pollfd fds[], int *nb, int i) {
    close(fds[i].fd);
    fds[i] = fds[*nb - 1];
    (*nb)--;
}

/**
 * @brief One read(), then sends back what was read.
 * @return The result of read(): 0 on EOF, -1 on error.
 */
ssize_t echo_once(int fd) {
    char buf[512];
    ssize_t n = read(fd, buf, sizeof buf);
    if (n > 0 && send_all(fd, buf, n) == -1) {
        return -1;              /* client left */
    }
    return n;
}

int main(void) {
    int listener = create_listener(PORT);
    signal(SIGPIPE, SIG_IGN);           /* EPIPE */

    struct pollfd fds[MAX] = {
        { .fd = listener, .events = POLLIN, .revents = 0 },
    };
    int nb = 1;

    for (;;) {
        if (poll(fds, nb, -1) == -1) {
            if (errno == EINTR) {
                continue;
            }
            fail("poll");
        }
        if (fds[0].revents & POLLIN) {      /* new client */
            add_client(fds, &nb, accept(listener, NULL, NULL));
        }
        for (int i = 1; i < nb; i++) {
            if (fds[i].revents & (POLLERR | POLLNVAL)) {  /* error: no read */
                remove_client(fds, &nb, i--);
                continue;
            }
            if (fds[i].revents & (POLLIN | POLLHUP)) {
                if (echo_once(fds[i].fd) <= 0) {
                    remove_client(fds, &nb, i--); /* EOF */
                }
            }
        }
    }
}
