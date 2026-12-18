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
#define _POSIX_C_SOURCE 200809L /* mq_timedsend(), clock_gettime() */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <fcntl.h>
#include <sys/time.h>

#ifdef __APPLE__
#include "macosx/mqueue.h"
#elif __linux__
#include <mqueue.h>
#endif

/**
 * @file posix_msg_sender.c
 *
 * @brief A sender application using POSIX mqueue.
 *
 * It sends the current date until Ctrl-C. When the queue is full, it waits at
 * most one second at a time with mq_timedsend(), then tests keep_running
 * again: Ctrl-C stops it even if the signal does not interrupt the wait, as
 * with the emulation of the queues on macOS.
 */

volatile sig_atomic_t keep_running = 1;

void handle_sigint(int sig) {
    (void) sig;
    keep_running = 0;
}

int main(int argc, char *argv[]) {
    mqd_t mq;
    struct timeval hour;
    struct timespec deadline;
    struct sigaction action;

    /* Initialize the structure to zero before use. */
    memset(&action, '\0', sizeof(action));

    /* Set the new handler */
    action.sa_handler = &handle_sigint;
    sigemptyset(&action.sa_mask);

    /* Install the new handler of the SIGINT signal */
    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    if (argc != 2) {
        fprintf(stderr, "Usage: %s mqueue_name\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    mq = mq_open(argv[1], O_WRONLY | O_CREAT, 0600, NULL);
    if (mq == (mqd_t) - 1) {
        perror(argv[1]);
        exit(EXIT_FAILURE);
    }

    while (keep_running) {
        gettimeofday(&hour, NULL);
        clock_gettime(CLOCK_REALTIME, &deadline);
        deadline.tv_sec += 1;
        if (mq_timedsend(mq, (char *) &hour, sizeof(hour), 1, &deadline) == -1) {
            if (errno == ETIMEDOUT || errno == EINTR) {
                continue; /* not sent: test keep_running again */
            }
            perror("mq_timedsend");
            break;
        }
    }

    mq_close(mq);
    mq_unlink(argv[1]); /* the sender created the queue: it removes it */

    return EXIT_SUCCESS;
}
