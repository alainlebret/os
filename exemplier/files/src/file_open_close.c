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

#include <fcntl.h>     /* open() */
#include <stdio.h>     /* perror() */
#include <stdlib.h>    /* EXIT_SUCCESS, EXIT_FAILURE */
#include <unistd.h>    /* close() */

/**
 * @file file_open_close.c
 * @brief Opens a file, checks the result of each system call, closes the file.
 *
 * Course "Operating Systems", chapter "Introduction".
 *
 * A system call that fails returns -1 and sets errno; perror() displays the
 * matching message on the standard error. The program opens data.txt in the
 * current directory: run it once without this file, then create the file.
 *
 * \code{.bash}
 *   $ ./file_open_close
 *   open: No such file or directory
 *   $ touch data.txt
 *   $ ./file_open_close
 *   $ echo $?
 *   0
 * \endcode
 */

int main(void) {
    int fd = open("data.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    if (close(fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
