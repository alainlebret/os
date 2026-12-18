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
#include "macosx/mqueue.h"

#include <errno.h>

int mq_unlink(const char *pathname) {
    char fs_pathname[MQ_FS_NAME_MAX];
    int n;

    if ((n = mq_get_fs_pathname(pathname, fs_pathname)) != 0) {
        errno = n; /* EINVAL or ENAMETOOLONG */
        return -1;
    }
    if (unlink(fs_pathname) == -1) {
        return -1;
    }
    return 0;
}
