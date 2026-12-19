# Memory Examples

This section contains examples related to memory management in C. Below is a list of the source files with descriptions and links to their content.

| File Name         | Description                                                               | Link |
|-------------------|---------------------------------------------------------------------------|------|
| `memory_01.c`     | Demonstrates getting the page size from the virtual memory                | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_01.c) |
| `memory_02.c`     | Shows the memory map of a simple process                                  | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_02.c) |
| `memory_03.c`     | Shows the memory map of a process using a dynamic library                 | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_03.c) |
| `memory_04.c`     | Heap allocations to observe in the memory map (`/proc/<PID>/maps` on Linux, `vmmap <PID>` on macOS); stopping with Ctrl-C before `free()` is not a real leak (see `memory_05a.c` for one)                 | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_04.c) |
| `memory_05a.c`    | A real memory leak: a function allocates an array and returns without freeing it, so its address is lost (to run with `valgrind --leak-check=full`) | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_05a.c) |
| `memory_05b.c`    | Frees the memory before exiting, even after Ctrl-C: the handler sets a flag, `sigsuspend()` waits without race condition | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_05b.c) |
| `memory_06.c`     | Displays the full memory layout of a process (text, data, BSS, heap, stack) using external symbols `etext`, `edata`, `end` (on macOS: `get_etext()`, `get_edata()`, `get_end()`, which the compiler marks as deprecated: the warnings are expected) | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_06.c) |
| `memory_07.c`     | Displays the addresses of functions, of a local variable (stack), of a small block (heap) and of a large block, which glibc allocates with `mmap()` outside the heap | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/memory_07.c) |
| `mmap1.c`         | Maps a file into memory with `mmap()` (size from `fstat()` on the open descriptor), writes it to the terminal, then reads the mapping like an array                         | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap1.c) |
| `mmap2.c`         | Copies a file (like `cp`) with two mappings and `memcpy()` | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap2.c) |
| `page_size.c` | Displays the page size with the POSIX function `sysconf(_SC_PAGESIZE)` (POSIX variant of `memory_01.c`) (course, chapter "Mémoire virtuelle") | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/page_size.c) |
| `mmap_toupper.c` | Modifies a file in place through a `MAP_SHARED` mapping (converts it to upper case) (course, chapter "Mémoire virtuelle") | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap_toupper.c) |
| `mmap_anonymous.c` | Allocates 1 GiB with an anonymous mapping (`MAP_ANONYMOUS`); only the touched page receives a frame (course, chapter "Mémoire virtuelle") | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap_anonymous.c) |
| `mmap_private_shared.c` | A child writes one byte through a mapping of a file: with `MAP_PRIVATE` neither the parent nor the file changes, with `MAP_SHARED` both do (demonstration of the course, chapter "Mémoire virtuelle") | [View](https://github.com/alainlebret/os/blob/master/exemplier/memory/src/mmap_private_shared.c) |
