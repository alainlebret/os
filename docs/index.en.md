# POSIX system programming

![User-space processes and kernel objects (file, pipe, semaphore, message queue, socket, signal), linked by their system calls](assets/programmation-systeme.svg)

The examples of this site come with my operating systems course, taught from
2011 to 2014 at Paris-Est Créteil University and since 2016 at ENSICAEN. Each
example is a short, complete program that shows one mechanism of a POSIX
system: create a process, share memory, synchronize threads, talk through a
socket. Each page below describes the examples of a chapter, then shows their
code. *Ce site existe aussi [en français](https://alainlebret.github.io/os/fr/).*

## Chapters

| Chapter | Topics |
| :--- | :--- |
| [Processes](c/process.md) | `fork()`, `exec()`, `wait()`, zombies and orphans, process groups |
| [Shell scripts](c/shell.md) | Variables, substitutions, tests, loops and functions in Bash |
| [Files and directories](c/files.md) | `open()`, `read()`, `write()`, file offsets shared after `fork()`, file systems |
| [Memory](c/memory.md) | Process layout, `mmap()`, page size |
| [Synchronization](c/synchronization.md) | Races, mutexes, semaphores, condition variables, file locks |
| [Interprocess communication](c/interprocess.md) | Signals, pipes, message queues, shared memory, timers |
| [Sockets](c/sockets.md) | TCP and UDP clients and servers, iterative and concurrent servers |
| [I/O multiplexing](c/multiplexing.md) | `select()` and `poll()` |
| [Threads](c/threads.md) | POSIX threads, arguments, shared variables, detached threads |
| [Various](c/various.md) | Other examples |
| [Rust examples](rust.md) | Some of the C examples rewritten in Rust with the `nix` crate |

Start with [Getting started](getting-started.md) to build and run them.

The code is on [GitHub](https://github.com/alainlebret/os), under the
[Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0) license.
