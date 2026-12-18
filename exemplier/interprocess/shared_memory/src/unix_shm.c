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
#include <stdio.h>          /* printf()                 */
#include <stdlib.h>         /* exit(), malloc(), free() */
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>      /* key_t, sem_t, pid_t      */
#include <sys/shm.h>        /* shmat(), IPC_RMID        */
#include <fcntl.h>          /* for O_* constants */
#include <semaphore.h>      /* sem_open(), sem_destroy(), sem_wait().. */

/**
 * @file unix_shm.c
 *
 * Example using child processes sharing System V memory and POSIX semaphore.
 * The children inherit the attached memory: no key is needed (IPC_PRIVATE).
 * Link with \c -lpthread.
 *
 * @author Alain Lebret
 * @version	1.0.2
 * @date 2016-11-01
 */

#define MAX_CHILDREN 50

int *shared_value; /* shared variable */
sem_t *sem;        /* sync semaphore */

/**
 * Handles a fatal error. It displays a message, then exits.
 */
void handle_fatal_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

/**
 * Reads an integer between 1 and max; exits if the input is not valid.
 */
int read_integer(int max) {
    long value;

    if (scanf("%ld", &value) != 1 || value < 1 || value > max) {
        fprintf(stderr, "An integer between 1 and %d is expected.\n", max);
        exit(EXIT_FAILURE);
    }
    return (int) value;
}

/**
 * Initializes the shared memory and semaphore's value.
 * @return The number of child processes
 */
int initialize(void) {
    int number_children; /* fork count */
    int sem_value;       /* semaphore value */
    int shmid;           /* shared memory id */

    printf("How many children do you want to fork:\n");
    number_children = read_integer(MAX_CHILDREN);

    /* 1: mutual exclusion (one child at a time in the critical section);
       > 1: several children may modify the shared value at the same time */
    printf("Enter a semaphore value: ");
    sem_value = read_integer(MAX_CHILDREN);

    /* initialize a shared variable in shared memory */
    shmid = shmget(IPC_PRIVATE, sizeof(int), 0600 | IPC_CREAT);
    if (shmid < 0) {  /* shared memory error check */
        handle_fatal_error("Error [shmget()]");
    }

    shared_value = (int *) shmat(shmid, NULL, 0); /* attach to memory */
    if (shared_value == (void *) -1) {
        shmctl(shmid, IPC_RMID, NULL); /* do not leave the segment behind */
        handle_fatal_error("Error [shmat()]");
    }
    /* Removed now, but the segment is destroyed only when the last process
       that has attached it detaches it or ends, even after a crash */
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        handle_fatal_error("Error [shmctl()]");
    }
    *shared_value = 0;
    printf("shared value=%d is allocated in shared memory.\n\n", *shared_value);

    /* initialize semaphores for shared processes */
    sem = sem_open("/pSem", O_CREAT | O_EXCL, 0600, sem_value);
    if (sem == SEM_FAILED) {
        handle_fatal_error("Error [sem_open()]");
    }
    /* name of semaphore is "/pSem", semaphore is reached using this name */
    sem_unlink("/pSem");
    /* unlink prevents the semaphore existing forever */
    /* if a crash occurs during the execution         */
    printf("semaphores initialized.\n\n");
    fflush(stdout);  /* before fork(): do not duplicate the stdio buffer */

    return number_children;
}

/**
 * Manages the parent process. Parent is waiting for his child.
 */
void manage_parent(void) {
    printf("Parent process (PID %ld)\n", (long) getpid());

    /* wait for all children: wait() returns -1 (errno ECHILD) when none is left */
    while (wait(NULL) > 0) {
        ;
    }
    printf("\nParent: All children have exited.\n");

    /* shared memory detach */
    shmdt(shared_value);

    /* cleanup semaphores */
    if (sem_close(sem) == -1) {
        handle_fatal_error("Error closing semaphore");
    }
}

/**
 * Manages the child process. Child enters critical section and modifies the
 * shared value.
 */
void manage_child(int child_number) {
    printf("Child %d process (PID %ld)\n", child_number, (long) getpid());

    sem_wait(sem);           /* P operation */
    printf("Child %d is in critical section.\n", child_number);
    sleep(1);
    *shared_value +=
            child_number % 3;  /* increment by 0, 1 or 2 based on number */
    printf("Child %d: new value = %d.\n", child_number, *shared_value);
    sem_post(sem);           /* V operation */
    printf("Child %d gets out of critical section.\n", child_number);

    if (sem_close(sem) == -1) {
        handle_fatal_error("Error closing semaphore");
    }

}

int main(void) {
    pid_t pid = 1;       /* > 0: parent, even if no child is created */
    int number_children; /* fork count */
    int child_number;

    number_children = initialize();

    /* fork child processes */
    for (child_number = 0; child_number < number_children; child_number++) {
        pid = fork();
        if (pid < 0) {
            handle_fatal_error("Error [fork()]");
        } else if (pid == 0)
            break;  /* child processes */
    }

    if (pid > 0) {
        manage_parent();
    } else {
        manage_child(child_number);
    }

    return EXIT_SUCCESS;
}

