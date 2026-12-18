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

/**
 * @file wait_for_child.h
 *
 * @brief wait_for_child(): blocking waitpid() on one given child, started
 * again when a signal interrupts it (EINTR).
 */

#ifndef WAIT_FOR_CHILD_H
#define WAIT_FOR_CHILD_H

#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

/* Wait for the given child; start again if a signal interrupts the wait. */
static int wait_for_child(pid_t child, int *status)
{
    pid_t result;
    do {
        result = waitpid(child, status, 0);
    } while (result == -1 && errno == EINTR);
    return result == -1 ? -1 : 0;
}

#endif
