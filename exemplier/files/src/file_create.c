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

#include <stdio.h>     /* printf() */
#include <stdlib.h>    /* exit() */
#include <fcntl.h>     /* open() opening flags and file modes */
#include <unistd.h>    /* close() */
#include <sys/stat.h>
#include <sys/types.h>

/**
 * @file file_create.c
 *
 * Demonstrates the use of the open() system call to safely create a new file
 * with specified permissions. The kernel removes the permissions set in the
 * umask of the process: the file gets mode & ~umask. With the usual umask 022,
 * the group does not obtain the write permission that is requested here (see
 * "umask" and "ls -l").
 */

/**
 * @brief Handles a fatal error and exits the program. 
 * Displays the provided error message using perror and exits with failure.
 * @param msg The error message to display before exiting.
 */
void handle_fatal_error_and_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int fd;         /* File descriptor */
    char *filename; /* Path at which to create the new file.  */
    mode_t mode;    /* Permissions for the new file.  */

    /* argc should be 2 */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    filename = argv[1];
    mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH; /* Requested: user and group read/write, others read */

    /* Create the file */
    fd = open(filename, O_WRONLY | O_EXCL | O_CREAT, mode);
    if (fd == -1) {
        handle_fatal_error_and_exit("Error [open()]");
    }

    if (close(fd) == -1) {
        perror("Error closing file");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
