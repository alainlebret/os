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

#include <unistd.h>  /* write and read */
#include <stdio.h>   /* perror() */
#include <fcntl.h>   /* open, O_CREAT, O_WRONLY */
#include <stdlib.h>  /* exit */

/**
 * @file file_copy.c
 *
 * Copies the text typed on the keyboard to a file named file.out. It reads input 
 * from the keyboard and writes it to the file until there is no more input.
 * Warning: an existing file.out is replaced.
 */

#define SIZE            80

/**
 * @brief Writes the n bytes of buf: write() may write only a part of them.
 * @return 0, or -1 on error.
 */
int write_all(int fd, const char *buf, size_t n) {
    size_t done = 0;

    while (done < n) {
        ssize_t written = write(fd, buf + done, n - done);
        if (written == -1) {
            return -1;
        }
        done += written;
    }
    return 0;
}

int main(void) {
    int fd;
    ssize_t nb_read;
    char buffer[SIZE] = {0};

    fd = open("file.out", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Error opening file.out");
        exit(EXIT_FAILURE);
    }

    const char prompt[] = "Type your input (Ctrl+D to end):\n";
    /* sizeof - 1: without the final '\0' */
    if (write_all(STDOUT_FILENO, prompt, sizeof(prompt) - 1) == -1) {
        perror("Error writing the prompt");
        close(fd);
        exit(EXIT_FAILURE);
    }

    while ((nb_read = read(STDIN_FILENO, buffer, SIZE)) > 0) {
        if (write_all(fd, buffer, (size_t) nb_read) == -1) {
            perror("Error writing file.out");
            close(fd);
            exit(EXIT_FAILURE);
        }
    }
    if (nb_read == -1) {
        perror("Error reading standard input");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (close(fd) == -1) {
        perror("Error closing file");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
