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
#include <stdio.h>      /* fgets(), printf(), fprintf(), perror() */
#include <stdlib.h>     /* exit() */
#include <string.h>     /* memset(), strlen() */
#include <errno.h>      /* errno, EINTR */
#include <signal.h>     /* signal(), SIGPIPE */
#include <unistd.h>     /* read(), write(), close() */
#include <arpa/inet.h>  /* htons(), inet_pton() */
#include <netinet/in.h> /* struct sockaddr_in */
#include <sys/socket.h> /* socket(), connect() */

/**
 * @file echo_client.c
 * @brief Running example: TCP client of the echo server (port 5001).
 *
 * Course, chapter "Sockets", slides "Client -- demander la connexion au
 * serveur" and "Le client attend un écho de la même taille".
 *
 * The client sends each line read on the standard input to the server,
 * reads an echo of the same length and displays it. Ctrl-D closes the
 * connection: the server reads EOF.
 *
 * Key points:
 *   - the echo is not read with a single read(): TCP is a byte stream, so
 *     read_all() continues until all the bytes sent have come back;
 *   - with a host name rather than an address, use getaddrinfo() (slide
 *     "Complément -- résoudre un nom et essayer les adresses").
 * The port can be changed at compile time: -DPORT=5002.
 *
 * \code{.bash}
 *   $ ./echo_client 127.0.0.1
 *   hello
 *   echo: hello
 *   ^D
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
 * @brief Reads exactly count bytes, unless the connection is closed before.
 * @return The number of bytes read (less than count on EOF), or -1 on error.
 */
ssize_t read_all(int fd, char *buf, size_t count) {
    size_t total = 0;
    while (total < count) {
        ssize_t n = read(fd, buf + total, count - total);
        if (n == -1 && errno == EINTR) {
            continue;
        }
        if (n == -1) {
            return -1;
        }
        if (n == 0) {
            break;             /* EOF */
        }
        total += n;
    }
    return total;
}

int main(int argc, char *argv[]) {
    struct sockaddr_in srv;
    char line[512];
    char reply[sizeof line];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s ip\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        fail("socket");
    }
    memset(&srv, 0, sizeof srv);
    srv.sin_family = AF_INET;
    srv.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &srv.sin_addr) != 1) {
        fprintf(stderr, "Invalid IPv4 address\n");
        exit(EXIT_FAILURE);
    }
    if (connect(fd, (struct sockaddr *) &srv, sizeof srv) == -1) {
        fail("connect");
    }
    signal(SIGPIPE, SIG_IGN);      /* server left: EPIPE */

    while (fgets(line, sizeof line, stdin) != NULL) {
        size_t len = strlen(line);
        if (send_all(fd, line, len) == -1) {
            fail("send");
        }
        ssize_t n = read_all(fd, reply, len);
        if (n == -1) {
            fail("read");
        }
        if ((size_t) n != len) {   /* EOF before the end: server left */
            fprintf(stderr, "Incomplete echo\n");
            exit(EXIT_FAILURE);
        }
        printf("echo: %.*s", (int) n, reply);    /* no final '\0' in reply */
    }
    close(fd);                     /* EOF for the server */

    return EXIT_SUCCESS;
}
