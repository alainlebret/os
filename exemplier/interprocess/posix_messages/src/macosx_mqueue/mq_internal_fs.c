/*
 * Emulation of the POSIX message queues for macOS.
 *
 * From posix-macos-addons by Stanislav Pankevich (Apache License 2.0):
 *     https://github.com/stanislaw/posix-macos-addons
 * adapted from the code of W. Richard Stevens, "UNIX Network Programming,
 * Volume 2: Interprocess Communications".
 *
 * This file has been modified for this repository: see README.md in
 * src/macosx_mqueue.
 */
#include "macosx/mqueue-internal.h"

#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

const size_t MQ_FS_NAME_MAX = PATH_MAX;

static const size_t MQ_NAME_MAX = 32;

static size_t safe_strlen(const char *str, size_t max_len) {
    const char *end = (const char *) memchr(str, '\0', max_len);
    if (end == NULL) {
        return max_len;
    } else {
        return end - str;
    }
}

/**
 * Copies the directory of the queues in dir, with a final '/'. Only the user
 * can write in it: /tmp would let anybody plant a file with the name of a
 * queue.
 */
static void get_directory(char *dir, size_t size) {
#ifdef _CS_DARWIN_USER_TEMP_DIR
    size_t length = confstr(_CS_DARWIN_USER_TEMP_DIR, dir, size);
    if (length > 0 && length <= size) {
        return;
    }
#endif
    snprintf(dir, size, "/tmp/");
}

int mq_get_fs_pathname(const char *const pathname, char *const out_pathname) {
    if (pathname[0] != '/') {
        return EINVAL;
    }

    size_t pathname_len = safe_strlen(pathname, MQ_NAME_MAX);
    if (pathname_len >= MQ_NAME_MAX) {
        return ENAMETOOLONG; /* user input: an error, not an assert() */
    }

    if (strchr(pathname + 1, '/') != NULL) {
        return EINVAL; /* "/../name" would leave the directory */
    }

    char dir[PATH_MAX];
    get_directory(dir, sizeof(dir));

    int written = snprintf(out_pathname, MQ_FS_NAME_MAX, "%s%s", dir,
                           pathname + 1);
    if (written < 0 || (size_t) written >= MQ_FS_NAME_MAX) {
        return ENAMETOOLONG;
    }
    return 0;
}

/**
 * Tells whether the date is reached (NULL: never).
 */
static int is_past(const struct timespec *date) {
    struct timespec now;

    if (date == NULL) {
        return 0;
    }
    clock_gettime(CLOCK_REALTIME, &now);
    return now.tv_sec > date->tv_sec ||
           (now.tv_sec == date->tv_sec && now.tv_nsec >= date->tv_nsec);
}

int mq_wait(struct mq_hdr *mqhdr, const struct timespec *abs_timeout) {
    const struct timespec pause = {0, 1000000}; /* 1 ms */
    int result;

    if (abs_timeout == NULL) {
        result = pthread_cond_wait(&mqhdr->mqh_wait, &mqhdr->mqh_lock);
    } else {
        result = pthread_cond_timedwait(&mqhdr->mqh_wait, &mqhdr->mqh_lock,
                                        abs_timeout);
    }
    if (result == 0 || result == ETIMEDOUT) {
        return result;
    }

    /* On macOS, a process-shared condition variable waited on from two
     * processes that map the queue at different addresses may return EINVAL
     * at once, with the mutex still held. The wait is then done by polling:
     * the mutex is released during a short pause, otherwise the other process
     * could never change the queue, and the date is checked here. */
    pthread_mutex_unlock(&mqhdr->mqh_lock);
    nanosleep(&pause, NULL);
    pthread_mutex_lock(&mqhdr->mqh_lock);
    return is_past(abs_timeout) ? ETIMEDOUT : 0;
}
