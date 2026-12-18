/**
 * @file mqueue-internal.h
 *
 * @author Stanislav Pankevich (https://github.com/stanislaw/posix-macos-addons),
 * Apache License 2.0, adapted from the code of W. Richard Stevens, "UNIX
 * Network Programming, Volume 2: Interprocess Communications". This file has
 * been modified for this repository: see src/macosx_mqueue/README.md.
 *
 * A message queue mechanism for MacOSX
 */

#ifndef _MQUEUE_INTERNAL_H_
#define _MQUEUE_INTERNAL_H_

#include <stddef.h>
#include <time.h>

#include "macosx/mqueue.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const size_t MQ_FS_NAME_MAX;

/**
 * Builds the path of the file that holds the queue, in the temporary
 * directory of the user.
 * @return 0, or an errno value (EINVAL, ENAMETOOLONG).
 */
int mq_get_fs_pathname(const char *const pathname, char *const out_pathname);

/**
 * Waits for a change of the queue. The caller holds the mutex of the queue,
 * and must test its condition again after the call.
 * @param abs_timeout The date of the end of the wait (NULL: no limit).
 * @return 0, or ETIMEDOUT.
 */
int mq_wait(struct mq_hdr *mqhdr, const struct timespec *abs_timeout);

#ifdef __cplusplus
}
#endif

#endif /* _MQUEUE_INTERNAL_H_ */
