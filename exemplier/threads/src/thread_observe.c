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
#include <pthread.h>    /* pthread_create(), pthread_join() */
#include <stdio.h>      /* printf(), fprintf() */
#include <stdlib.h>     /* atoi(), exit() */
#include <string.h>     /* strerror() */
#include <unistd.h>     /* getpid(), sleep() */

/**
 * @file thread_observe.c
 * @brief Starts two threads that sleep, so that `ps -L` can list the
 * threads of the process (Linux).
 *
 * Course, chapter "Threads", slide "Observer les threads d'un processus
 * sous Linux".
 *
 * The threads sleep for 30 seconds, or for the number of seconds given as
 * argument.
 *
 * Key points:
 *   - one line per thread: the main thread and the two others;
 *   - the same PID on the three lines, a different LWP on each one;
 *   - the LWP of the main thread is the PID of the process.
 *
 * \code{.bash}
 *   $ ./thread_observe                  # terminal 1
 *   In another terminal: ps -L -p 1075 -o pid,lwp
 *   $ ps -L -p 1075 -o pid,lwp          # terminal 2
 *       PID     LWP
 *      1075    1075
 *      1075    1076
 *      1075    1077
 * \endcode
 */

#define THREAD_COUNT 2
#define DEFAULT_DELAY 30

/**
 * @brief Exits with a message if a Pthreads call has failed.
 * @param err Value returned by the call (0 on success).
 * @param call Name of the call.
 */
static void check_pthread(int err, const char *call) {
    if (err != 0) {
        fprintf(stderr, "%s: %s\n", call, strerror(err));
        exit(EXIT_FAILURE);
    }
}

static void *wait_a_little(void *arg) {
    const unsigned *delay = arg;
    sleep(*delay);
    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t tids[THREAD_COUNT];
    unsigned delay = DEFAULT_DELAY;

    if (argc > 1) {
        int value = atoi(argv[1]);
        if (value <= 0) {
            fprintf(stderr, "Usage: %s [seconds]\n", argv[0]);
            return EXIT_FAILURE;
        }
        delay = (unsigned) value;
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_create(&tids[i], NULL, wait_a_little, &delay),
                      "pthread_create");
    }

    printf("In another terminal: ps -L -p %ld -o pid,lwp\n", (long) getpid());
    fflush(stdout);

    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_join(tids[i], NULL), "pthread_join");
    }

    return EXIT_SUCCESS;
}
