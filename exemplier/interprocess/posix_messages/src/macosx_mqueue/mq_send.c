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
#include "macosx/mqueue.h"

#include <assert.h>
#include <stdint.h>
#include <time.h>

int mq_send(mqd_t mqd, const char *ptr, size_t len, unsigned int prio) {
    assert(sizeof(((struct timespec *) 0)->tv_sec) == 8);

    struct timespec distant_future;
    distant_future.tv_nsec = 0;
    distant_future.tv_sec = (int64_t)(UINT64_MAX / 2);

    return mq_timedsend(mqd, ptr, len, prio, &distant_future);
}
