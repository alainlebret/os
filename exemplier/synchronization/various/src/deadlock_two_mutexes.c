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
#include <stdio.h>      /* printf(), fprintf() */
#include <stdlib.h>     /* exit() */
#include <string.h>     /* strcmp(), strerror() */
#include <unistd.h>     /* sleep() */

/**
 * @file deadlock_two_mutexes.c
 *
 * Two threads need the same two mutexes.
 * Course, chapter "Synchronisation", slides "Interblocage -- deux mutex
 * acquis en ordre inverse" and "Imposer le même ordre de prise".
 *
 *   - opposite: T1 takes m1 then m2, T2 takes m2 then m1. Each thread holds
 *     the mutex that the other one waits for: the program NEVER ends
 *     (Ctrl-C to stop it);
 *   - same: both threads take m1 then m2, and the program ends.
 *
 * sleep(1) gives the other thread time to take its first mutex. Without it,
 * the deadlock would still be possible, but rare: hard to find by testing.
 * Compile with \c -pthread.
 *
 * \code{.bash}
 *   $ ./deadlock_two_mutexes same
 *   T1: holds m1, asks for m2
 *   T1: holds m1 and m2
 *   T2: holds m1, asks for m2
 *   T2: holds m1 and m2
 *   both threads are done
 *   $ ./deadlock_two_mutexes opposite
 *   T1: holds m1, asks for m2
 *   T2: holds m2, asks for m1
 *   ^C
 * \endcode
 */

struct named_mutex {
    const char *name;
    pthread_mutex_t mutex;
};

struct named_mutex m1 = { "m1", PTHREAD_MUTEX_INITIALIZER };
struct named_mutex m2 = { "m2", PTHREAD_MUTEX_INITIALIZER };

struct task {
    const char *thread_name;
    struct named_mutex *first;
    struct named_mutex *second;
};

void *take_both(void *arg) {
    const struct task *task = arg;

    pthread_mutex_lock(&task->first->mutex);
    printf("%s: holds %s, asks for %s\n", task->thread_name,
           task->first->name, task->second->name);
    fflush(stdout);
    sleep(1);                  /* the other thread takes its first mutex */

    pthread_mutex_lock(&task->second->mutex);
    printf("%s: holds %s and %s\n", task->thread_name,
           task->first->name, task->second->name);
    pthread_mutex_unlock(&task->second->mutex);
    pthread_mutex_unlock(&task->first->mutex);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2 || (strcmp(argv[1], "same") != 0 &&
                      strcmp(argv[1], "opposite") != 0)) {
        fprintf(stderr, "Usage: %s same|opposite\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct task task1 = { "T1", &m1, &m2 };
    struct task task2 = { "T2", &m1, &m2 };
    if (strcmp(argv[1], "opposite") == 0) {
        task2.first = &m2;
        task2.second = &m1;
    }

    pthread_t t1, t2;
    int err;
    if ((err = pthread_create(&t1, NULL, take_both, &task1)) != 0 ||
        (err = pthread_create(&t2, NULL, take_both, &task2)) != 0) {
        fprintf(stderr, "pthread_create: %s\n", strerror(err));
        exit(EXIT_FAILURE);
    }
    if ((err = pthread_join(t1, NULL)) != 0 ||
        (err = pthread_join(t2, NULL)) != 0) {
        fprintf(stderr, "pthread_join: %s\n", strerror(err));
        exit(EXIT_FAILURE);
    }
    printf("both threads are done\n");

    return EXIT_SUCCESS;
}
