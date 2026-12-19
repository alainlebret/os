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
#include <stdio.h>     /* printf(), fprintf(), perror() */
#include <stdlib.h>    /* mkstemp(), exit() */
#include <string.h>    /* strcmp() */
#include <sys/mman.h>  /* mmap(), munmap() */
#include <sys/wait.h>  /* waitpid() */
#include <unistd.h>    /* fork(), pread(), write(), dup(), unlink() */

/**
 * @file mmap_private_shared.c
 * @brief Compares MAP_PRIVATE and MAP_SHARED: does the parent see what its
 * child writes, and is the file modified?
 *
 * Course, chapter "Mémoire virtuelle", demonstration.
 *
 * A temporary file contains 'a'. The parent maps its first byte, then the
 * child writes 'A' through the mapping. Once the child has ended, the
 * parent displays the byte read in its mapping, then the byte of the file.
 *
 * Key points:
 *   - MAP_PRIVATE: the child writes in its own copy of the page, neither
 *     the parent nor the file changes;
 *   - MAP_SHARED: the parent and the file both see the new byte;
 *   - the mapping stays valid after close(fd).
 *
 * \code{.bash}
 *   $ ./mmap_private_shared private
 *   parent: a
 *   file: a
 *   $ ./mmap_private_shared shared
 *   parent: A
 *   file: A
 * \endcode
 */

/**
 * @brief Handles a fatal error and exits.
 * @param msg Error message displayed before exiting.
 */
static void handle_fatal_error_and_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

/**
 * @brief Waits for the child and checks that it ended successfully.
 * @param child PID of the child.
 */
static void wait_child(pid_t child) {
    int status;

    if (waitpid(child, &status, 0) == -1) {
        handle_fatal_error_and_exit("waitpid");
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS) {
        fprintf(stderr, "The child did not end successfully.\n");
        exit(EXIT_FAILURE);
    }
}

/**
 * @brief Creates a temporary file that contains 'a'; it has no name left
 * and disappears when its last descriptor and mapping are closed.
 * @return Descriptor open for reading and writing.
 */
static int create_file(void) {
    char path[] = "/tmp/mmap_private_shared-XXXXXX";
    int fd = mkstemp(path);

    if (fd == -1) {
        handle_fatal_error_and_exit("mkstemp");
    }
    if (unlink(path) == -1) {
        handle_fatal_error_and_exit("unlink");
    }
    if (write(fd, "a", 1) != 1) {
        handle_fatal_error_and_exit("write");
    }
    return fd;
}

int main(int argc, char *argv[]) {
    if (argc != 2 || (strcmp(argv[1], "private") != 0
                      && strcmp(argv[1], "shared") != 0)) {
        fprintf(stderr, "Usage: %s private|shared\n", argv[0]);
        return EXIT_FAILURE;
    }
    int share = strcmp(argv[1], "private") == 0 ? MAP_PRIVATE : MAP_SHARED;

    int fd = create_file();
    int file_view = dup(fd);           /* to read the file at the end */
    if (file_view == -1) {
        handle_fatal_error_and_exit("dup");
    }

    char *p = mmap(NULL, 1, PROT_READ | PROT_WRITE, share, fd, 0);
    if (p == MAP_FAILED) {
        handle_fatal_error_and_exit("mmap");
    }
    if (close(fd) == -1) {             /* the mapping stays valid */
        handle_fatal_error_and_exit("close");
    }

    pid_t child = fork();
    if (child == -1) {
        handle_fatal_error_and_exit("fork");
    }
    if (child == 0) {
        p[0] = 'A';
        _exit(EXIT_SUCCESS);
    }
    wait_child(child);                 /* the write is over */

    char byte;
    if (pread(file_view, &byte, 1, 0) != 1) {
        handle_fatal_error_and_exit("pread");
    }
    printf("parent: %c\n", p[0]);
    printf("file: %c\n", byte);

    munmap(p, 1);
    close(file_view);

    return EXIT_SUCCESS;
}
