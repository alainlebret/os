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
#include <signal.h>    /* sigaction(), sig_atomic_t */
#include <stdio.h>     /* fopen(), fprintf(), printf(), perror() */
#include <stdlib.h>    /* EXIT_SUCCESS, EXIT_FAILURE */
#include <time.h>      /* nanosleep() */

/**
 * @file graceful_stop.c
 * @brief A service that saves its state, then stops, on SIGTERM.
 *
 * Course "Operating Systems", chapter "Signaux", demonstration.
 *
 * The handler only sets a flag. The main loop ends the current step, sees
 * the flag, saves the state and returns. SIGKILL cannot be caught: the
 * process ends at once and nothing is saved (exit code 137 = 128 + 9 in the
 * shell).
 * Warning: the program writes state.txt, and replaces it if it exists.
 *
 * \code{.bash}
 *   $ ./graceful_stop &
 *   [1] 1234
 *   $ kill -TERM 1234
 *   state saved: 25 steps
 *   $ ./graceful_stop &
 *   [1] 1240
 *   $ kill -KILL 1240
 * \endcode
 */

#define STATE_FILE "state.txt"
#define STEP_DURATION_NS 200000000L   /* 0.2 s */

static volatile sig_atomic_t stop_requested = 0;

/**
 * @brief Handler of SIGTERM: only sets the flag (async-signal-safe).
 * @param sig Number of the received signal.
 */
static void on_sigterm(int sig) {
    (void) sig;
    stop_requested = 1;
}

/**
 * @brief Does one short step of work (simulated by a pause).
 */
static void do_one_step(void) {
    struct timespec duration = {0, STEP_DURATION_NS};

    nanosleep(&duration, NULL);
}

/**
 * @brief Saves the number of steps done.
 * @param steps Number of steps.
 * @return 0 on success, -1 on error.
 */
static int save_state(long steps) {
    FILE *file = fopen(STATE_FILE, "w");

    if (file == NULL) {
        return -1;
    }
    fprintf(file, "%ld\n", steps);
    if (fclose(file) == EOF) {
        return -1;
    }
    printf("state saved: %ld steps\n", steps);
    return 0;
}

int main(void) {
    struct sigaction sa = {0};
    long steps = 0;

    sa.sa_handler = on_sigterm;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    while (!stop_requested) {
        do_one_step();
        steps++;
    }

    if (save_state(steps) == -1) {
        perror(STATE_FILE);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
