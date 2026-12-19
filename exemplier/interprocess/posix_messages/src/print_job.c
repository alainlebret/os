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
#include <stdio.h>     /* fprintf(), perror() */
#include <stdlib.h>    /* strtoul() */
#include <string.h>    /* strlen() */

#ifdef __APPLE__
#include "macosx/mqueue.h"
#elif __linux__
#include <mqueue.h>
#endif

/**
 * @file print_job.c
 * @brief Sends one print job, with a priority, to the POSIX queue "/print".
 *
 * Course "Operating Systems", chapter "Files de messages", demonstration.
 * To be used with print_spooler.c, which creates the queue.
 *
 * The program opens the existing queue in write only mode, sends the name of
 * the job without its final '\0', and closes its descriptor. It does not
 * call mq_unlink(): the spooler created the queue and removes its name.
 *
 * \code{.bash}
 *   $ ./print_job 1 exam.pdf
 * \endcode
 */

#define QUEUE_NAME "/print"     /* created by print_spooler */

int main(int argc, char *argv[]) {
    int rc = EXIT_SUCCESS;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s priority job\n", argv[0]);
        return EXIT_FAILURE;
    }
    unsigned int prio = (unsigned int) strtoul(argv[1], NULL, 10);

    mqd_t mq = mq_open(QUEUE_NAME, O_WRONLY);
    if (mq == (mqd_t) -1) {
        perror("mq_open");
        return EXIT_FAILURE;
    }
    if (mq_send(mq, argv[2], strlen(argv[2]), prio) == -1) {
        perror("mq_send");
        rc = EXIT_FAILURE;
    }
    if (mq_close(mq) == -1) {
        perror("mq_close");
        rc = EXIT_FAILURE;
    }
    return rc;
}
