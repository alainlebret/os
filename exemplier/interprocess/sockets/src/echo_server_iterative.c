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
#include <signal.h>     /* signal(), SIGPIPE */
#include <stdint.h>     /* uint16_t */
#include <unistd.h>     /* read(), write(), close() */
#include <arpa/inet.h>  /* htons(), htonl(), ntohs(), inet_ntop() */
#include <netinet/in.h> /* struct sockaddr_in, INADDR_LOOPBACK */
#include <sys/socket.h> /* socket(), bind(), listen(), accept(), setsockopt() */

/**
 * @file echo_server_iterative.c
 * @brief Running example: iterative TCP echo server on port 5001.
 *
 * Course, chapter "Sockets", slides "Serveur -- créer, associer, écouter",
 * "Serveur -- accepter un client à la fois" and "Le serveur renvoie chaque
 * morceau lu".
 *
 * The server sends back to the client everything it receives, until the
 * client closes the connection, then accepts the next client.
 *
 * Key points:
 *   - listening socket != communication socket;
 *   - TCP is a byte stream: write() may write less than requested, hence
 *     send_all();
 *   - SIGPIPE is ignored: writing to a client that left gives EPIPE;
 *   - SO_REUSEADDR allows restarting the server
 *     despite connections in TIME_WAIT;
 *   - limit: while serve() runs, a second client is not served (see
 *     echo_server_concurrent.c).
 * The port can be changed at compile time: -DPORT=5002 (default 5001:
 * on macOS, port 5000 is used by the AirPlay receiver).
 *
 * \code{.bash}
 *   $ ./echo_server_iterative          # terminal 1
 *   client 127.0.0.1:48512
 *   $ nc 127.0.0.1 5001                # terminal 2 (or echo_client)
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
    if (n == -1) {
        perror("read");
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

int main(void) {
    int listener = create_listener(PORT);
    signal(SIGPIPE, SIG_IGN);      /* EPIPE */
    for (;;) {
        struct sockaddr_in cli;
        socklen_t addr_len = sizeof cli;
        char ip[INET_ADDRSTRLEN];
        int conn = accept(listener, (struct sockaddr *) &cli, &addr_len);
        if (conn == -1) {
            /* As in the slide, the server stops; a real server would go on
               after a transient error such as ECONNABORTED */
            fail("accept");
        }
        inet_ntop(AF_INET, &cli.sin_addr, ip, sizeof ip);
        printf("client %s:%d\n", ip, ntohs(cli.sin_port));
        fflush(stdout);
        serve(conn);
        close(conn);
    }
}
