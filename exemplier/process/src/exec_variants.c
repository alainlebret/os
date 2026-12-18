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
 * @file exec_variants.c
 *
 * @brief The exec family side by side: each variant runs in a child, then
 * the parent prints the child's exit code.
 *
 * - l / v : arguments as a list or as an array;
 * - p     : search in PATH (otherwise, a path);
 * - e     : environment given by the caller.
 * The last three variants are classic mistakes, made on purpose.
 *
 * Course, chapter "Processus", slides "La même commande, quatre écritures"
 * and "Les erreurs classiques avec exec": the slides use ls -l /tmp; here,
 * ls -ld /tmp prints a single line.
 */

extern char **environ;

/** Child code: one exec variant per number. */
static void run_variant(int number)
{
    char *args[] = {"ls", "-ld", "/tmp", NULL};
    char *empty_env[] = {NULL};

    switch (number) {
    case 1: /* l: list + path */
        execl("/bin/ls", "ls", "-ld", "/tmp", (char *)NULL);
        break;
    case 2: /* lp: list + PATH search */
        execlp("ls", "ls", "-ld", "/tmp", (char *)NULL);
        break;
    case 3: /* v: array + path */
        execv("/bin/ls", args);
        break;
    case 4: /* vp: array + PATH search */
        execvp(args[0], args);
        break;
    case 5: /* le: list + path + environment (empty here) */
        execle("/usr/bin/env", "env", (char *)NULL, empty_env);
        break;
    case 6: /* ve: array + path + environment (the parent's one) */
        execve("/bin/ls", args, environ);
        break;
    case 7: /* MISTAKE: argv[0] forgotten, "hello" becomes argv[0] */
        execlp("echo", "hello", "world", (char *)NULL);
        break;
    case 8: /* MISTAKE: "ls -ld" is not a program name */
        execlp("ls -ld", "ls -ld", (char *)NULL);
        break;
    default: /* MISTAKE: without p, "ls" is a path relative to the current directory */
        execl("ls", "ls", (char *)NULL);
        break;
    }
    perror("exec"); /* reached only if exec failed */
    _exit(127);
}

/** Creates a child for one variant, waits for it and prints its exit code. */
static void start_variant(int number, const char *title)
{
    int status;
    pid_t pid;

    printf("\n--- %d. %s\n", number, title);
    fflush(stdout); /* nothing left in the buffer for the child to copy */
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {
        run_variant(number);
    }
    if (wait_for_child(pid, &status) == -1) {
        perror("waitpid");
        exit(EXIT_FAILURE);
    }
    if (WIFEXITED(status)) {
        printf("    exit code: %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("    killed by signal %d\n", WTERMSIG(status));
    }
}

int main(void)
{
    start_variant(1, "execl(\"/bin/ls\", \"ls\", \"-ld\", \"/tmp\", NULL)");
    start_variant(2, "execlp(\"ls\", \"ls\", \"-ld\", \"/tmp\", NULL)");
    start_variant(3, "execv(\"/bin/ls\", args)");
    start_variant(4, "execvp(args[0], args)");
    start_variant(5, "execle(\"/usr/bin/env\", \"env\", NULL, empty_env): prints nothing");
    start_variant(6, "execve(\"/bin/ls\", args, environ)");
    start_variant(7, "MISTAKE execlp(\"echo\", \"hello\", \"world\", NULL)");
    start_variant(8, "MISTAKE execlp(\"ls -ld\", \"ls -ld\", NULL)");
    start_variant(9, "MISTAKE execl(\"ls\", \"ls\", NULL)");
    return EXIT_SUCCESS;
}
