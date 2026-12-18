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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>    /* uintptr_t */
#include <sys/types.h>
#include <unistd.h>

/**
 * @file memory_07.c
 *
 * This program demonstrates the memory layout of a process by printing the
 * addresses of the main function, another function, a local variable (stack),
 * and two dynamically allocated memory blocks.
 *
 * With glibc, malloc() takes a small block from the heap, but asks the kernel
 * for a large one (128 KiB or more by default) with an anonymous mmap(): its
 * address is outside the heap. Compare the two addresses with the [heap] line
 * of /proc/<PID>/maps (see memory_04.c).
 */

#define SMALL_SIZE 100UL          /* 100 bytes */
#define LARGE_SIZE 100000000UL    /* 100 MB */

void print_stack_location(void) {
    int stack_variable;
    printf("Location of stack variable inside function: %p\n", (void *)&stack_variable);
}

int main(void) {
    void *small_block;
    void *large_block;

    /* ISO C forbids converting a function pointer directly to void *:
     * go through an integer type (uintptr_t) */
    printf("Location of main() function code: %p\n", (void *) (uintptr_t) main);
    printf("Location of print_stack_location() function code: %p\n", (void *) (uintptr_t) print_stack_location);
    
    print_stack_location(); /* Function call to demonstrate stack location */

    small_block = malloc(SMALL_SIZE);
    large_block = malloc(LARGE_SIZE);
    if (small_block == NULL || large_block == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        free(small_block);  /* free(NULL) does nothing */
        free(large_block);
        return EXIT_FAILURE;
    }

    printf("Location of small block (heap): %p\n", small_block);
    printf("Location of large block (mmap() with glibc): %p\n", large_block);

    free(small_block); /* Free the allocated memory */
    free(large_block);
    return EXIT_SUCCESS;
}
