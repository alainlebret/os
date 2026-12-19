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
#include <fcntl.h>     /* O_* */
#include <stdio.h>     /* printf(), getchar(), perror() */
#include <stdlib.h>    /* malloc(), free() */
#include <sys/types.h> /* ssize_t */

#ifdef __APPLE__
#include "macosx/mqueue.h"
#elif __linux__
#include <mqueue.h>
#endif

/**
 * @file print_spooler.c
 * @brief Spooler: creates the POSIX message queue "/print", receives jobs.
 *
 * Course "Operating Systems", chapter "Files de messages", demonstration.
 * To be used with print_job.c.
 *
 * The spooler creates the queue, waits for the Enter key while the jobs are
 * sent, then receives them: highest priority first, then order of arrival.
 * It finally closes its descriptor and removes the name of the queue.
 * The reception buffer must be at least mq_msgsize bytes long (EMSGSIZE
 * otherwise), and a message is not a '\0'-terminated string.
 *
 * If the spooler is interrupted, the queue remains and the next creation
 * fails (EEXIST). On Linux, "rm /dev/mqueue/print" removes it.
 *
 * \code{.bash}
 *   $ ./print_spooler                  # terminal 1
 *   Queue ready: /print (press Enter once the 3 jobs are sent)
 *   $ ./print_job 0 cv.pdf             # terminal 2
 *   $ ./print_job 1 plan.pdf
 *   $ ./print_job 1 exam.pdf
 *   [1] plan.pdf                       # terminal 1, after Enter
 *   [1] exam.pdf
 *   [0] cv.pdf
 * \endcode
 */

#define QUEUE_NAME "/print"
#define JOB_COUNT 3

/**
 * @brief Receives one job and prints its priority and its name.
 * @param mq Descriptor of the queue, open for reading.
 * @return 0 on success, -1 on error.
 */
static int receive_one(mqd_t mq) {
    struct mq_attr attr;
    unsigned int prio;

    if (mq_getattr(mq, &attr) == -1) {
        perror("mq_getattr");
        return -1;
    }
    char *buf = malloc(attr.mq_msgsize);
    if (buf == NULL) {
        perror("malloc");
        return -1;
    }
    ssize_t n = mq_receive(mq, buf, attr.mq_msgsize, &prio);
    if (n == -1) {
        perror("mq_receive");
    } else {
        printf("[%u] %.*s\n", prio, (int) n, buf);
    }
    free(buf);
    return n == -1 ? -1 : 0;
}

int main(void) {
    int rc = EXIT_SUCCESS;
    mqd_t mq = mq_open(QUEUE_NAME, O_RDONLY | O_CREAT | O_EXCL, 0600, NULL);

    if (mq == (mqd_t) -1) {
        perror("mq_open");
        return EXIT_FAILURE;
    }
    printf("Queue ready: %s (press Enter once the %d jobs are sent)\n",
           QUEUE_NAME, JOB_COUNT);
    getchar();

    for (int i = 0; i < JOB_COUNT; i++) {
        if (receive_one(mq) == -1) {
            rc = EXIT_FAILURE;
            break;
        }
    }

    if (mq_close(mq) == -1) {
        perror("mq_close");
        rc = EXIT_FAILURE;
    }
    if (mq_unlink(QUEUE_NAME) == -1) {
        perror("mq_unlink");
        rc = EXIT_FAILURE;
    }
    return rc;
}
