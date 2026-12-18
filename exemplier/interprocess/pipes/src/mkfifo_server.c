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
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <limits.h>  /* INT_MIN, INT_MAX */
#include <sys/types.h>
#include <sys/stat.h>

/**
 * @file mkfifo_server.c
 *
 * A server program that returns the result of a request "a <op> b" sent by a client (op is
 * '+', '-', '*' or '/').
 * They both communicate using fifos.
 *
 * Simplification: each read() is taken as one whole request. A pipe is a
 * stream of bytes, so this holds only because requests are short and the
 * client waits for each response before sending the next one.
 */

#define QUESTION "cli2serv"
#define RESPONSE "serv2cli"
#define QUERY_SIZE 32      /* '\n' and '\0' included; same value in mkfifo_client.c */
#define RESPONSE_SIZE 32   /* same value in mkfifo_client.c */
/* SECURITY NOTE: predictable FIFO names in shared directories are vulnerable to local attacks.
 * Production code should use private directories, strict permissions, and peer validation. */

/**
 * Reads the expression "a <op> b" (op = '+', '-', '*' or '/') from the
 * the named pipe of given descriptor \c fdq and calculates it. The response
 * is sent to the named pipe of given descriptor \c fdr. The server stops when
 * receiving the string "Pouce!".
 * @param fdr The descriptor of the named pipe for the response to the client.
 * @param fdq The descriptor of the named pipe to receive queries from the client.
 */
void manage_server(int fdr, int fdq);

int main(void) {
    int fdq;
    int fdr;

    /* If the client leaves, write() fails with EPIPE instead of killing the
       server with SIGPIPE: the server can then remove the FIFOs */
    signal(SIGPIPE, SIG_IGN);

    unlink(QUESTION);
    unlink(RESPONSE);

    /* Create the named pipes */
    if (mkfifo(QUESTION, 0644) == -1 || mkfifo(RESPONSE, 0644) == -1) {
        perror("Unable to create the named pipes");
        exit(EXIT_FAILURE);
    }

    /* Wait until a client opens the pipes */
    fdq = open(QUESTION, O_RDONLY);
    if (fdq == -1) {
        fprintf(stderr, "Unable to access to input named pipe %s\n", QUESTION);
        exit(EXIT_FAILURE);
    }

    fdr = open(RESPONSE, O_WRONLY);
    if (fdr == -1) {
        fprintf(stderr, "Unable to access to output named pipe %s\n", RESPONSE);
        exit(EXIT_FAILURE);
    }

    manage_server(fdr, fdq);

    close(fdq);
    close(fdr);

    unlink(QUESTION);
    unlink(RESPONSE);

    return EXIT_SUCCESS;
}

void manage_server(int fdr, int fdq) {
    long long operand1, operand2, result = 0;
    const char *error;
    char operator;
    char question[QUERY_SIZE];
    char response[RESPONSE_SIZE];
    ssize_t bytes_read, bytes_written;

    while (1) {
        bytes_read = read(fdq, question, sizeof(question) - 1);
        if (bytes_read == -1) {
            perror("Error reading from pipe");
            break;
        }
        if (bytes_read == 0) { /* EOF: the client has closed the pipe */
            break;
        }
        question[bytes_read] = '\0'; /* Null-terminate the question */

        if (strncmp(question, "Pouce!", 6) == 0) {
            snprintf(response, sizeof(response), "OK");
            if (write(fdr, response, strlen(response) + 1) == -1) { /* +1 for '\0' */
                perror("Error writing to pipe");
            }
            break;
        }

        /* SECURITY NOTE: parse the operator as a char to avoid writing a string
         * into one-byte storage. The operands are limited to the range of an int:
         * the result then always fits in a long long. %11lld reads at most 11
         * characters, enough for any int. */
        if (sscanf(question, "%11lld %c %11lld", &operand1, &operator, &operand2) < 3) {
            snprintf(response, sizeof(response), "Error");
        } else if (operand1 < INT_MIN || operand1 > INT_MAX ||
                   operand2 < INT_MIN || operand2 > INT_MAX) {
            snprintf(response, sizeof(response), "Out of range");
        } else {
            error = NULL;
            switch (operator) {
                case '+' :
                    result = operand1 + operand2;
                    break;
                case '-' :
                    result = operand1 - operand2;
                    break;
                case '*' :
                    result = operand1 * operand2;
                    break;
                case '/' :
                    if (operand2 == 0) {
                        error = "NaN";
                    } else {
                        result = operand1 / operand2;
                    }
                    break;
                default :
                    /* No 'continue': the client waits for a response */
                    error = "Invalid Op";
                    break;
            }

            if (error != NULL) {
                snprintf(response, sizeof(response), "%s", error);
            } else {
                snprintf(response, sizeof(response), "%lld", result);
            }
        }

        bytes_written = write(fdr, response, strlen(response) + 1);
        if (bytes_written == -1) {
            perror("Error writing to pipe");
            break;
        }
    }
}
