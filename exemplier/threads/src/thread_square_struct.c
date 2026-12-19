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
#include <stdlib.h>     /* exit() */
#include <string.h>     /* strerror() */

/**
 * @file thread_square_struct.c
 * @brief Gives a thread its argument and the place of its result in a
 * structure that belongs to the main thread.
 *
 * Course, chapter "Threads", slides "Calculer dans une structure fournie
 * par le principal" and "Créer le thread, attendre et afficher le
 * résultat".
 *
 * Key points:
 *   - the structure must stay alive until pthread_join() returns;
 *   - the main thread reads the result only after pthread_join();
 *   - nothing to free: compare with thread_square.c, where the result is
 *     allocated on the heap.
 *
 * \code{.bash}
 *   $ ./thread_square_struct
 *   49
 * \endcode
 */

struct square_task {
    unsigned input;
    unsigned result;
};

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

static void *square(void *arg) {
    struct square_task *task = arg;
    task->result = task->input * task->input;
    return &task->result;
}

int main(void) {
    struct square_task task = { .input = 7, .result = 0 };
    pthread_t tid;
    void *result;

    check_pthread(pthread_create(&tid, NULL, square, &task),
                  "pthread_create");
    check_pthread(pthread_join(tid, &result), "pthread_join");

    const unsigned *value = result;
    printf("%u\n", *value);

    return EXIT_SUCCESS;
}
