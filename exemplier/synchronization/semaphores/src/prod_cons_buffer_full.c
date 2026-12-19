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
#include <pthread.h>    /* pthread_create(), pthread_join(), mutex */
#include <semaphore.h>  /* sem_init(), sem_wait(), sem_post(), sem_getvalue() */
#include <stdio.h>      /* printf(), fprintf(), perror() */
#include <stdlib.h>     /* exit() */
#include <string.h>     /* strerror() */
#include <unistd.h>     /* sleep() */

/**
 * @file prod_cons_buffer_full.c
 *
 * Producer / consumer with a buffer of three slots: what happens when the
 * buffer is full?
 * Course, chapter "Synchronisation", slide "Démonstration -- quand le tampon
 * est plein".
 *
 *   - empty (3): free slots;
 *   - full (0): pages ready to be removed;
 *   - m: mutex that protects buffer, in and out.
 * The producer deposits three pages, then asks for a fourth slot. It waits
 * in sem_wait(&empty) WITHOUT holding the mutex, so the consumer can remove
 * a page and give a slot back.
 *
 * A third semaphore, requested, starts the consumer only when the buffer is
 * full: the trace is the same at each run.
 * See prod_cons_3_semaphores.c for a producer and a consumer that run freely.
 *
 * LINUX ONLY: sem_init() is not implemented under macOS (ENOSYS).
 * Compile with \c -pthread.
 *
 * \code{.bash}
 *   $ ./prod_cons_buffer_full
 *   start: empty = 3, full = 0
 *   put: 1
 *   put: 2
 *   put: 3
 *   buffer full: empty = 0, full = 3
 *   producer: asks for another slot
 *   take: 1
 *   put: 4
 *   end: empty = 0, full = 3
 * \endcode
 */

#define N 3

int buffer[N];
int in = 0, out = 0;           /* circular indices */
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
sem_t empty, full;
sem_t requested;               /* the producer asks for a fourth slot */

void put(int x) {
    buffer[in] = x;
    in = (in + 1) % N;
}

int take(void) {
    int x = buffer[out];
    out = (out + 1) % N;
    return x;
}

void deposit(int page) {
    sem_wait(&empty);          /* first a free slot... */
    pthread_mutex_lock(&m);    /* ...then the mutex */
    put(page);
    printf("put: %d\n", page);
    pthread_mutex_unlock(&m);
    sem_post(&full);
}

/**
 * Displays the two counters. Call it only when no other thread is changing
 * them.
 */
void print_counters(const char *moment) {
    int free_slots, pages;

    sem_getvalue(&empty, &free_slots);
    sem_getvalue(&full, &pages);
    printf("%s: empty = %d, full = %d\n", moment, free_slots, pages);
}

void *producer(void *a) {
    (void) a;
    for (int page = 1; page <= N; page++) {
        deposit(page);
    }
    print_counters("buffer full");
    printf("producer: asks for another slot\n");
    sem_post(&requested);
    deposit(N + 1);            /* waits until the consumer removes a page */
    return NULL;
}

void *consumer(void *a) {
    (void) a;
    sem_wait(&requested);
    sleep(1);                  /* leaves time to see the producer waiting */

    sem_wait(&full);
    pthread_mutex_lock(&m);
    printf("take: %d\n", take());
    pthread_mutex_unlock(&m);
    sem_post(&empty);          /* gives a slot back: the producer resumes */
    return NULL;
}

int main(void) {
    pthread_t prod, cons;
    int err;

    if (sem_init(&empty, 0, N) == -1 ||      /* free slots */
        sem_init(&full, 0, 0) == -1 ||       /* pages ready */
        sem_init(&requested, 0, 0) == -1) {
        perror("sem_init (not supported on macOS)");
        exit(EXIT_FAILURE);
    }
    print_counters("start");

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
    print_counters("end");

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&requested);

    return EXIT_SUCCESS;
}
