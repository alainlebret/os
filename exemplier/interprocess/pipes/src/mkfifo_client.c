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
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

/**
 * @file mkfifo_client.c
 *
 * A client program that sends a request to a server to calculate a <op> b.
 * They both communicate using two fifos.
 */

#define QUESTION "cli2serv"
#define RESPONSE "serv2cli"
#define QUERY_SIZE 32      /* '\n' and '\0' included; same value in mkfifo_server.c */
#define RESPONSE_SIZE 32   /* same value in mkfifo_server.c */

/**
 * Reads one whole line from stdin. A line that is too long is refused, not
 * cut: the server would compute another expression.
 * @param query The buffer that receives the line.
 * @param size The size of the buffer.
 * @return 1 if a line has been read, 0 on EOF.
 */
int read_query(char *query, int size);

/**
 * Reads the expression "a <op> b" from stdin and sends it to the server
 * through the named pipe of given descriptor \c fdq. The response from the
 * server is read from the named pipe of given descriptor \c fdr and is
 * send to stdout. The function exit when receiving "OK".
 * @param fdr The descriptor of the named pipe for the response from the server.
 * @param fdq The descriptor of the named pipe to send queries to the server.
 */
void manage_client(int fdr, int fdq);

int main(void) {
    int fdq;
    int fdr;

    fdq = open(QUESTION, O_WRONLY);
    if (fdq == -1) {
        fprintf(stderr, "Unable to access to input named pipe %s\n", QUESTION);
        fprintf(stderr, "Please, run server first!\n");
        exit(EXIT_FAILURE);
    }

    fdr = open(RESPONSE, O_RDONLY);
    if (fdr == -1) {
        fprintf(stderr, "Unable to access to output named pipe %s\n", RESPONSE);
        fprintf(stderr, "Please, run server first!\n");
        exit(EXIT_FAILURE);
    }

    manage_client(fdr, fdq);

    close(fdq);
    close(fdr);

    return EXIT_SUCCESS;
}

int read_query(char *query, int size) {
    int c;

    while (1) {
        printf("Enter expression (a <op> b): ");
        if (fgets(query, size, stdin) == NULL) {
            return 0;
        }
        if (strchr(query, '\n') != NULL || feof(stdin)) {
            return 1;
        }
        /* No '\n': fgets() has stopped before the end of the line */
        while ((c = getchar()) != '\n' && c != EOF) {
            /* ignore the rest of the line */
        }
        printf("Expression too long (at most %d characters)\n", size - 2);
    }
}

void manage_client(int fdr, int fdq) {
    char response[RESPONSE_SIZE + 1];
    char query[QUERY_SIZE];
    ssize_t bytes_written, bytes_read;

    /* EOF (Ctrl-D): closing the pipes also stops the server */
    while (read_query(query, sizeof(query))) {
        bytes_written = write(fdq, query, strlen(query));
        if (bytes_written == -1) {
            perror("Error writing to pipe");
            break;
        }

        /* One read() = one response: true here because the server answers each
           short request before the next one (a pipe is a byte stream) */
        bytes_read = read(fdr, response, sizeof(response) - 1);
        if (bytes_read == -1) {
            perror("Error reading from pipe");
            break;
        }
        if (bytes_read == 0) { /* EOF: the server has closed the pipe */
            break;
        }
        response[bytes_read] = '\0'; /* Null-terminate the response */

        printf("Client -> %s\n", query);
        printf("Server -> %s\n", response);

        if (strcmp(response, "OK") == 0) {
            break;
        }
    }
}
