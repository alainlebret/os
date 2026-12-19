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
#include <unistd.h>     /* close() */
#include <arpa/inet.h>  /* htons(), htonl(), inet_ntop() */
#include <netinet/in.h> /* struct sockaddr_in, INADDR_LOOPBACK */
#include <sys/socket.h> /* socket(), bind(), recvfrom(), sendto() */

/**
 * @file udp_echo_server.c
 * @brief Running example: UDP echo receiver on port 5001.
 *
 * Course, chapter "Sockets", slides "Un écho UDP, du client au serveur",
 * "Lire un datagramme avec un tampon borné" and "Renvoyer le datagramme
 * reçu" (the last two in the supplements).
 *
 * The receiver binds its socket to port 5001, waits for datagrams with
 * recvfrom() and sends each one back to its sender with sendto().
 *
 * Key points:
 *   - only the type changes: SOCK_DGRAM; no listen(), no accept();
 *   - a single socket for all the clients;
 *   - the echo goes back to the address filled in by recvfrom();
 *   - one reception = one whole datagram (a too small buffer truncates it).
 * The port can be changed at compile time: -DPORT=5002.
 *
 * \code{.bash}
 *   $ ./udp_echo_server                 # terminal 1
 *   5 bytes from 127.0.0.1
 *   $ ./udp_echo_client 127.0.0.1 hello # terminal 2
 *   echo: hello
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

int main(void) {
    struct sockaddr_in addr, cli;
    char buf[1500];

    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1) {
        fail("socket");
    }
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    /* 127.0.0.1: only the programs of this machine can reach the server.
       INADDR_ANY would accept the whole network, on all the interfaces */
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(fd, (struct sockaddr *) &addr, sizeof addr) == -1) {
        fail("bind");
    }

    for (;;) {
        socklen_t addr_len = sizeof cli;
        char ip[INET_ADDRSTRLEN];
        ssize_t n = recvfrom(fd, buf, sizeof buf, 0,
                             (struct sockaddr *) &cli, &addr_len);
        if (n == -1) {
            fail("recvfrom");
        }
        inet_ntop(AF_INET, &cli.sin_addr, ip, sizeof ip);
        printf("%zd bytes from %s\n", n, ip);
        fflush(stdout);
        if (sendto(fd, buf, n, 0,               /* echo */
                   (struct sockaddr *) &cli, addr_len) == -1) {
            perror("sendto");
        }
    }
}
