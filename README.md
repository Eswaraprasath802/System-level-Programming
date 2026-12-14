# System-level-Programming

Linux kernel module examples and experiments for learning kernel programming, Linux internals, system calls, memory management, and driver development.

Each file is a small, self-contained program focused on one concept. The user-space examples use **POSIX** APIs (`fork`, `wait`, pipes, POSIX threads, POSIX semaphores, signals, `mmap`-style memory handling), so they build and run on any POSIX-compliant system, with Linux as the primary target.

## POSIX Features Used

- **Processes:** `fork()`, `wait()`, `getpid()`
- **Threads:** POSIX threads (`pthread`), mutexes, spinlocks
- **Semaphores:** POSIX semaphores (binary and counting)
- **IPC:** pipes between a sender and receiver process
- **Signals and timers:** `alarm()` and signal handling

## Contents

### Processes and Scheduling
| File | Topic |
|------|-------|
| `fork.c` | Process creation with `fork()` |
| `wait.c` | Waiting on child processes |
| `pid.c` | Process IDs |
| `sheduler.c` | Scheduling experiments |
| `alarm.c` | Alarm / signal-based timing |

### Threads and Synchronization
| File | Topic |
|------|-------|
| `thread.c` | Basic threads |
| `pthread.c` | POSIX threads |
| `mutex.c` | Mutex locking |
| `spinlock.c` | Spinlocks |
| `rmlock.c` | Read-mostly locks |
| `atomic.c` | Atomic operations |
| `semaphone.c` | Semaphores |
| `binarysemaphore.c` | Binary semaphore |
| `countsemaphore.c` | Counting semaphore |

### Inter-Process Communication
| File | Topic |
|------|-------|
| `sender_pipe.c` | Pipe writer |
| `receiver_pipe.c` | Pipe reader |

### Memory Management
| File | Topic |
|------|-------|
| `myalloctaor.c` | Custom memory allocator |
| `pagefault.c` | Page fault behavior |

### Drivers, Interrupts and Filesystems
| File | Topic |
|------|-------|
| `mychardev.c` | Character device driver |
| `timer_irq_sim.c` | Timer interrupt simulation |
| `tinyfs.c` | Minimal filesystem |

### Other
| File | Topic |
|------|-------|
| `main.c` | Entry point / test driver |
| `samples.c` | Misc. samples |
| `doubt.c` | Scratch file for open questions |

## Requirements

- Linux (native or VM)
- `gcc`, `make`
- Kernel headers for the running kernel (needed for kernel modules):
  ```bash
  sudo apt install build-essential linux-headers-$(uname -r)
  ```

## Build and Run

```bash
git clone https://github.com/Eswaraprasath802/System-level-Programming.git
cd System-level-Programming
make
```

User-space (POSIX) examples:

```bash
gcc -pthread -o pthread pthread.c
./pthread
```

Kernel modules (run as root, inspect with `dmesg`):

```bash
sudo insmod mychardev.ko
dmesg | tail
sudo rmmod mychardev
```

> Test kernel modules in a VM. A bug in kernel code can crash the whole system.

## Learning Goals

- Linux kernel module lifecycle (`init` / `exit`)
- POSIX system calls and process management
- Synchronization primitives and their trade-offs
- Memory allocation and paging
- Character device and filesystem basics

## Author

[Eswaraprasath802](https://github.com/Eswaraprasath802)
