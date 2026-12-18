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
#include <pthread.h>    /* pthread_*, pthread_mutex_*, pthread_cond_* */
#include <stdio.h>      /* printf(), fprintf() */
#include <stdlib.h>     /* exit() */
#include <string.h>     /* strerror() */

/**
 * @file prod_cons_conditions.c
 *
 * Producer / consumer with a circular buffer of N slots, a mutex and two
 * condition variables (not_full, not_empty), between two threads.
 * Course, chapter "Synchronisation", slides "Variable de condition --
 * attendre que ready devienne vrai" and "Retester le prédicat dans une
 * boucle".
 *
 * The producer waits while the buffer is full (nb == N), the consumer
 * while it is empty (nb == 0); each one signals the other after its
 * operation. Works under macOS, unlike the version with anonymous
 * semaphores (../../semaphores/src/prod_cons_3_semaphores.c).
 *
 * In the lecture both threads loop forever; here the producer deposits
 * NB_ITEMS values and the consumer removes as many, so that the program
 * ends.
 *
 * \code{.bash}
 *   $ ./prod_cons_conditions
 *   0
 *   1
 *   ...
 *   19
 * \endcode
 */

#define N 8
#define NB_ITEMS 20

int buffer[N];
int in = 0, out = 0;           /* circular indices */

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty  = PTHREAD_COND_INITIALIZER;
int nb = 0;                    /* occupied slots */

void put(int x) {
    buffer[in] = x;
    in = (in + 1) % N;
}

int take(void) {
    int x = buffer[out];
    out = (out + 1) % N;
    return x;
}

void *producer(void *a) {
    (void) a;
    for (int i = 0; i < NB_ITEMS; i++) {
        pthread_mutex_lock(&m);
        while (nb == N) {
            pthread_cond_wait(&not_full, &m);
        }
        put(i);
        nb++;
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&m);
    }
    return NULL;
}

void *consumer(void *a) {
    (void) a;
    for (int k = 0; k < NB_ITEMS; k++) {
        pthread_mutex_lock(&m);
        while (nb == 0) {
            pthread_cond_wait(&not_empty, &m);
        }
        int x = take();
        nb--;
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&m);
        printf("%d\n", x);     /* outside the critical section */
    }
    return NULL;
}

int main(void) {
    pthread_t prod, cons;
    int err;

    if ((err = pthread_create(&prod, NULL, producer, NULL)) != 0 ||
        (err = pthread_create(&cons, NULL, consumer, NULL)) != 0) {
        fprintf(stderr, "pthread_create: %s\n", strerror(err));
        exit(EXIT_FAILURE);
    }
    if ((err = pthread_join(prod, NULL)) != 0 ||
        (err = pthread_join(cons, NULL)) != 0) {
        fprintf(stderr, "pthread_join: %s\n", strerror(err));
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
