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
#include <fcntl.h>     /* open() */
#include <unistd.h>    /* fork(), read(), write(), close() */
#include <stdio.h>     /* printf(), perror() */
#include <stdlib.h>    /* exit() */
#include <string.h>    /* strcmp(), strlen() */
#include <sys/wait.h>  /* wait() */

/**
 * @file shared_log.c
 * @brief Two processes write to the same log file, with or without O_APPEND.
 *
 * Course "Operating Systems", chapter "Fichiers et descripteurs",
 * problem of the shared log ("écrire dans le même journal").
 *
 * Each child calls open() itself: it has its own open file description, and
 * therefore its own current position, which starts at 0. Without O_APPEND,
 * the lines of one child overwrite the lines of the other. With O_APPEND,
 * each write() goes to the end of the file.
 * Warning: the program creates log.txt, and replaces it if it exists.
 *
 * \code{.bash}
 *   $ ./shared_log
 *   log.txt: 5 lines
 *   $ ./shared_log append
 *   log.txt: 10 lines
 * \endcode
 */

#define FILENAME "log.txt"
#define CHILD_COUNT 2
#define LINE_COUNT 5

/**
 * @brief Handles a fatal error and exits.
 * @param msg Error message displayed before exiting.
 */
void handle_fatal_error_and_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

/**
 * @brief Creates an empty log file.
 */
void create_empty_log(void) {
    int fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1) {
        handle_fatal_error_and_exit("open (creation)");
    }
    close(fd);
}

/**
 * @brief Writes the lines of one child, each with a single write().
 * @param number Number of the child (one digit: all lines have the same size).
 * @param append_flag O_APPEND, or 0 to write at the current position.
 */
void write_lines(int number, int append_flag) {
    char line[32];
    int fd = open(FILENAME, O_WRONLY | append_flag);

    if (fd == -1) {
        handle_fatal_error_and_exit("open (child)");
    }
    for (int i = 1; i <= LINE_COUNT; i++) {
        snprintf(line, sizeof(line), "child %d, line %d\n", number, i);
        if (write(fd, line, strlen(line)) == -1) {
            handle_fatal_error_and_exit("write");
        }
    }
    close(fd);
}

/**
 * @brief Counts the lines of the log file.
 * @return Number of lines.
 */
int count_lines(void) {
    int lines = 0;
    char c;
    ssize_t n;
    int fd = open(FILENAME, O_RDONLY);

    if (fd == -1) {
        handle_fatal_error_and_exit("open (reading)");
    }
    while ((n = read(fd, &c, 1)) > 0) {
        if (c == '\n') {
            lines++;
        }
    }
    if (n == -1) {
        handle_fatal_error_and_exit("read");
    }
    close(fd);
    return lines;
}

int main(int argc, char *argv[]) {
    int append_flag = 0;

    if (argc == 2 && strcmp(argv[1], "append") == 0) {
        append_flag = O_APPEND;
    } else if (argc != 1) {
        fprintf(stderr, "Usage: %s [append]\n", argv[0]);
        return EXIT_FAILURE;
    }

    create_empty_log();

    for (int number = 1; number <= CHILD_COUNT; number++) {
        pid_t pid = fork();

        if (pid == -1) {
            handle_fatal_error_and_exit("fork");
        }
        if (pid == 0) {
            write_lines(number, append_flag);
            exit(EXIT_SUCCESS);
        }
    }
    for (int i = 0; i < CHILD_COUNT; i++) {
        if (wait(NULL) == -1) {
            handle_fatal_error_and_exit("wait");
        }
    }

    printf("%s: %d lines\n", FILENAME, count_lines());
    return EXIT_SUCCESS;
}
