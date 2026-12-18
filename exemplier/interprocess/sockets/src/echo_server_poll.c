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
#include <stdio.h>      /* printf(), perror() */
#include <stdlib.h>     /* exit() */
#include <string.h>     /* memset() */
#include <errno.h>      /* errno, EINTR, EAGAIN */
#include <fcntl.h>      /* fcntl(), O_NONBLOCK */
#include <poll.h>       /* poll(), struct pollfd, POLLIN, POLLOUT */
#include <signal.h>     /* signal(), SIGPIPE */
#include <stdint.h>     /* uint16_t */
#include <unistd.h>     /* read(), write(), close() */
#include <arpa/inet.h>  /* htons(), htonl() */
#include <netinet/in.h> /* struct sockaddr_in, INADDR_LOOPBACK */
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
 *   - but a long processing, or a single blocking call, stops all the
 *     clients: the sockets are in non-blocking mode (O_NONBLOCK), and a
 *     client that sends without reading its echo delays nobody else;
 *   - each client has its own buffer. While it holds bytes to send back,
 *     the server waits for POLLOUT (the socket accepts data) and no longer
 *     for POLLIN: it reads the next block only once this one is sent;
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
#define BUFFER_SIZE 512

/** The bytes read from a client and not yet all sent back */
struct client {
    char buf[BUFFER_SIZE];
    size_t length;              /* bytes read; 0: nothing to send back */
    size_t sent;                /* bytes already sent back */
};

/**
 * @brief Displays the error message (perror), then exits.
 */
void fail(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

/**
 * @brief Puts fd in non-blocking mode: read(), write() and accept() then
 * fail with EAGAIN instead of waiting.
 */
void set_non_blocking(int fd) {
    int flags = fcntl(fd, F_GETFL);
    if (flags == -1 || fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        fail("fcntl");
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
    set_non_blocking(listener);
    return listener;
}

/**
 * @brief Adds the communication socket conn to the arrays (closes it if they
 * are full). Does nothing if accept() failed (conn is -1).
 */
void add_client(struct pollfd fds[], struct client clients[], int *nb, int conn) {
    if (conn == -1) {
        return;
    }
    if (*nb == MAX) {
        close(conn);            /* too many clients */
        return;
    }
    set_non_blocking(conn);
    fds[*nb].fd = conn;
    fds[*nb].events = POLLIN;
    fds[*nb].revents = 0;
    clients[*nb].length = 0;
    clients[*nb].sent = 0;
    (*nb)++;
}

/**
 * @brief Closes the socket of element i and replaces it by the last one.
 */
void remove_client(struct pollfd fds[], struct client clients[], int *nb, int i) {
    close(fds[i].fd);
    fds[i] = fds[*nb - 1];
    clients[i] = clients[*nb - 1];
    (*nb)--;
}

/**
 * @brief Tells whether a call failed only because it would have waited, or
 * because a signal arrived: it will be done again at a next turn.
 */
int must_retry(void) {
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
}

/**
 * @brief One step of the echo: reads a block if the buffer is empty, then
 * sends back what the socket accepts. Chooses the next event to wait for.
 * @return 0, or -1 if the client must be removed (EOF or error).
 */
int serve_once(struct pollfd *source, struct client *client) {
    ssize_t n;

    if (client->length == 0) {
        n = read(source->fd, client->buf, sizeof client->buf);
        if (n == 0) {
            return -1;                          /* EOF */
        }
        if (n == -1) {
            return must_retry() ? 0 : -1;
        }
        client->length = n;
        client->sent = 0;
    }

    n = write(source->fd, client->buf + client->sent,
              client->length - client->sent);
    if (n == -1) {
        if (!must_retry()) {
            return -1;                          /* client left */
        }
    } else {
        client->sent += n;
    }

    if (client->sent == client->length) {       /* all sent: read again */
        client->length = 0;
        source->events = POLLIN;
    } else {
        source->events = POLLOUT;
    }
    return 0;
}

int main(void) {
    static struct client clients[MAX];  /* clients[i] goes with fds[i] */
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
            add_client(fds, clients, &nb, accept(listener, NULL, NULL));
        }
        for (int i = 1; i < nb; i++) {
            if (fds[i].revents == 0) {
                continue;
            }
            if ((fds[i].revents & (POLLERR | POLLNVAL))  /* error: no read */
                || serve_once(&fds[i], &clients[i]) == -1) {
                remove_client(fds, clients, &nb, i--);
            }
        }
    }
}
