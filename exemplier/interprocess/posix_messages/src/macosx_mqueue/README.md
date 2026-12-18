# POSIX message queues for macOS

macOS does not provide the POSIX message queues. This directory contains an
emulation, compiled only on macOS: on Linux, the examples use the real queues
of the kernel.

## Origin

The `mq_*.c` files, with `include/macosx/mqueue.h` and
`include/macosx/mqueue-internal.h`, come from
[posix-macos-addons](https://github.com/stanislaw/posix-macos-addons) by
Stanislav Pankevich, under the Apache License 2.0. They are adapted from the
code of W. Richard Stevens, *UNIX Network Programming, Volume 2: Interprocess
Communications*.

Main changes made for this repository:

- the files of the queues are in the temporary directory of the user, no longer
  in `/tmp`;
- `mq_open()` refuses a symbolic link, a file of another user and a file whose
  size does not match its header;
- a name that is not valid gives an error (`EINVAL`, `ENAMETOOLONG`), no longer
  a failed `assert()`;
- all the waiting senders and receivers are woken up at each change;
- `mq_wait()` releases the mutex during a short pause when the condition
  variable cannot be used between two processes.

## Differences with Linux

- Default attributes (`mq_open()` with `attr = NULL`): 128 messages of 1024
  bytes, whereas Linux uses 10 messages of 8192 bytes (see the slides of chapter
  "Files de messages").
- A blocked `mq_send()` or `mq_receive()` is not interrupted by a signal: it
  never fails with `EINTR`. A program that must stop on Ctrl-C uses
  `mq_timedsend()` or `mq_timedreceive()` and tests its flag regularly (see
  `posix_msg_sender.c`).
- Only the processes of the same user can share a queue, whatever the mode given
  to `mq_open()`.
- The content of the file is trusted once the queue is open: a program of the
  same user that writes into it directly can make the others crash.
