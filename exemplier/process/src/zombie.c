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
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "wait_for_child.h"

/**
 * @file zombie.c
 *
 * @brief Shows a zombie child: the child ends at once, but the parent
 * collects its termination status only after Enter is pressed. Observe the
 * zombie (state Z) with ps in the meantime.
 */

int main(void)
{
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (pid == 0) {
        _exit(7);
    }
    printf("parent=%ld child=%ld\n", (long)getpid(), (long)pid);
    printf("In another terminal: ps -o pid,ppid,stat,comm -p %ld\n", (long)pid);
    puts("Then press Enter here to collect the termination status.");
    fflush(stdout);
    (void)getchar();
    int status;
    if (wait_for_child(pid, &status) == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }
    if (WIFEXITED(status)) {
        printf("termination status collected: exit code %d\n", WEXITSTATUS(status));
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
