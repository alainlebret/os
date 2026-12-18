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
#include <stdlib.h>    /* exit(), malloc() */

/**
 * @file memory_05a.c
 *
 * This program contains an intentional memory leak: a function allocates an
 * array of 10 integers and returns without freeing it. The only pointer to the
 * array was a local variable: once it has disappeared, nothing in the program
 * can free the array any more. Compare with memory_04.c, where the pointer
 * still exists when the process ends, and with memory_05b.c.
 *
 * \code{bash}
 *   $ valgrind --leak-check=full ./bin/memory_05a
 *   ...
 *   definitely lost: 40 bytes in 1 blocks
 * \endcode
 */

void use_array(void) {
    int *p;

    p = (int *) malloc(10 * sizeof(int));
    if (p == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    printf("Array of 10 integers at address %p\n", (void *) p);

    /* free(p) is missing: the address of the array is lost here */
}

int main(void) {
    use_array();

    printf("The array still exists, but its address is lost.\n");

    return EXIT_SUCCESS;
}
