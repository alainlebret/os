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

#include <stdio.h>     /* printf(), perror() */
#include <stdlib.h>    /* exit(), malloc(), free() */
#include <unistd.h>    /* getpid() */
#include <signal.h>    /* sigaction(), sigprocmask(), sigsuspend() */

/**
 * @file memory_05b.c
 *
 * This program allocates memory for an array of 10 integers, waits for Ctrl-C,
 * and then properly frees the allocated memory before exiting, demonstrating
 * proper memory management.
 *
 * The handler only sets a flag: main() frees the memory. SIGINT is blocked
 * while the flag is tested and sigsuspend() unblocks it and waits in a single
 * operation, so that a Ctrl-C is never missed (see signal_sigsuspend.c).
 */

static volatile sig_atomic_t stop = 0;

void handle_signal(int sig) {
    (void) sig;
    stop = 1;
}

int main(void) {
    int *p;
    struct sigaction sa;
    sigset_t block_mask, saved_mask;

    /* Setup memory */
    p = (int *) malloc(10 * sizeof(int));
    if (!p) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    /* Register the handler of SIGINT */
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("Error setting up sigaction");
        free(p);  /* Clean up before exit if sigaction setup fails */
        exit(EXIT_FAILURE);
    }

    /* Block SIGINT before testing the flag */
    sigemptyset(&block_mask);
    sigaddset(&block_mask, SIGINT);
    if (sigprocmask(SIG_BLOCK, &block_mask, &saved_mask) == -1) {
        perror("Error blocking SIGINT");
        free(p);
        exit(EXIT_FAILURE);
    }

    printf("Process with PID %ld is waiting. Press Ctrl-C to exit.\n", (long) getpid());
    while (!stop) {
        sigsuspend(&saved_mask);  /* Unblocks SIGINT and waits, atomically */
    }
    printf("\nSignal received. Cleaning up and exiting...\n");

    /* Cleanup and exit */
    free(p);
    p = NULL;

    return EXIT_SUCCESS;
}
