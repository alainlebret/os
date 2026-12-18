# POSIX system programming

![User-space processes and kernel objects (file, pipe, semaphore, message queue, socket, signal), linked by their system calls](../figures/programmation-systeme.svg)

The examples of this site come with my operating systems course, taught from
2011 to 2014 at Paris-Est Créteil University and since 2016 at ENSICAEN. Each
example is a short, complete program that shows one mechanism of a POSIX
system: create a process, share memory, synchronize threads, talk through a
socket. Each page below describes the examples of a chapter, then shows their
code. *Ce site existe aussi [en français](https://alainlebret.com/os/fr/).*

## Chapters

| Chapter | Topics |
| :--- | :--- |
| [Processes](../exemplier/process/README.md) | `fork()`, `exec()`, `wait()`, zombies and orphans, process groups |
| [Shell scripts](../exemplier/shell/README.md) | Variables, substitutions, tests, loops and functions in Bash |
| [Files and directories](../exemplier/files/README.md) | `open()`, `read()`, `write()`, file offsets shared after `fork()`, file systems |
| [Memory](../exemplier/memory/README.md) | Process layout, `mmap()`, page size |
| [Synchronization](../exemplier/synchronization/README.md) | Races, mutexes, semaphores, condition variables, file locks |
| [Interprocess communication](../exemplier/interprocess/README.md) | Signals, pipes, message queues, shared memory, timers |
| [Sockets](../exemplier/interprocess/README.md#sockets) | TCP and UDP clients and servers, iterative and concurrent servers |
| [I/O multiplexing](../exemplier/multiplexing/README.md) | `select()` and `poll()` |
| [Threads](../exemplier/threads/README.md) | POSIX threads, arguments, shared variables, detached threads |
| [Various](../exemplier/various/README.md) | Other examples |
| [Rust examples](../exemplier-rust/README.md) | Some of the C examples rewritten in Rust with the `nix` crate |

Start with [Getting started](getting-started.en.md) to build and run them.

The code is on [GitHub](https://github.com/alainlebret/os), under the
[Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0) license.
