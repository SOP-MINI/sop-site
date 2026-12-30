---
title: "L4 - Synchronization 1 - semaphore and rwlock"
date: 2022-02-07T19:57:36+01:00
weight: 50
---

# Tutorial 4 - Synchronization 1 - semaphore and rwlock

## The alarm - Semaphores

Write a multi-threaded timer program. User inputs
number of seconds it needs to be counted to the program and awaits response. 
Program starts separate thread for each new request. The thread sleeps
for given time and outputs "Wake up" response. Then the thread exits.

Program has a limit of 5 concurrent threads. If it receives more
requests, it outputs immediate response "Only 5 alarms can be set at the time".
Entering `quit` (or EOF) waits for all active timers to finish and terminates the program.

Limit on concurrent threads can be imposed with POSIX semaphore.

<em>solution <b>l4-1.c</b>:</em>
{{< includecode "l4-1.c" >}}

It is worth your time to analyze the above code in aspects not covered here (threads, error handling), please do it as an exercise.

Why it is necessary to allocate memory before we start the thread, can this be avoided?
{{< answer  >}} One common structure is not enough as each thread has to have its own, you can have an array of structures (`FS_NUM` sized) but then you need to  manage this array in the way you manage memory so it is easier to allocate a structure on a heap. Naturally this memory has to be released somewhere, in this case, in the thread itself. {{< /answer >}}

What is the semaphore used for?
{{< answer  >}} It keeps the count of threads that can still be started without exceeding  `FS_NUM`. Initially its value is set to 5 and before creating next thread it must be decreased by one. Zero value blocks the creation of the threads. Before the thread terminates it increases the semaphore by one. {{< /answer >}}

Why `sem_trywait` is used not just sem_wait before the new thread is created? What if we use `sem_wait` instead?
{{< answer  >}} We need to know that we reached the thread limit immediately so we can output deny message. With blocking wait we would wait until one of the threads finishes and increases the semaphore. {{< /answer >}}

What limits the concurrent alarms to 5?
{{< answer  >}} Semaphore, see the questions above. {{< /answer >}}


## Key-Value Store - Reader-Writer Lock (`rwlock`)

Write a multi-threaded in-memory key-value table program (10 integer slots indexed `0..9`) taking one command-line argument: the number of operations after which the program terminates. User enters commands from standard input:
- `get <0-9>` — starts a reader thread that sleeps for 2 seconds while reading `table[key]`, then prints its value.
- `set <0-9> <value>` — starts a writer thread that sleeps for 2 seconds while updating `table[key] = value`, then prints confirmation.
- `quit` (or EOF) — stops accepting new commands early, waits for all active threads to finish, and exits.

Multiple `get` requests should run concurrently, whereas `set` requires exclusive access: no reader or other writer may access the store while a writer holds the lock.

Synchronization can be implemented with a POSIX reader-writer lock (`pthread_rwlock_t`).

<em>solution <b>l4-2.c</b>:</em>
{{< includecode "l4-2.c" >}}

Try running several `get` commands in a row, and then mixing `set` with `get` commands, to observe how reader and writer threads overlap or block each other.

Why use `pthread_rwlock_t` here instead of a `pthread_mutex_t`?
{{< answer >}} A mutex allows only one thread at a time, so concurrent `get` calls would execute one after another (taking `N * 2` seconds for `N` reads). With `pthread_rwlock_rdlock`, any number of reader threads can hold the lock simultaneously and finish together in ~2 seconds, while `pthread_rwlock_wrlock` still gives writers exclusive access. {{< /answer >}}

What happens if `writer_func` uses `pthread_rwlock_rdlock` instead of `pthread_rwlock_wrlock`?
{{< answer >}} Multiple writers (and readers) could access `store->table[key]` at the same time, causing a data race (lost updates or readers seeing stale/inconsistent values). {{< /answer >}}

Why does `do_work` join all spawned threads before calling `pthread_rwlock_destroy`?
{{< answer >}} Joining ensures every reader and writer thread finishes before `store` goes out of scope and before `pthread_rwlock_destroy(&store.rwlock)` is called. Destroying a lock that is still held or waited on is undefined behavior. {{< /answer >}}

What problem can happen if `get` requests arrive continuously while a `set` thread is waiting?
{{< answer >}} Depending on the implementation and lock attributes, continuous overlapping readers can starve waiting writers (writer starvation), or vice versa if writers are preferred. POSIX provides non-standard attributes like `pthread_rwlockattr_setkind_np` on Linux if writer preference is needed, or `pthread_rwlock_tryrdlock` / `pthread_rwlock_trywrlock` for non-blocking attempts. {{< /answer >}}


Do the example tasks. During the laboratory you will have more time and a starting code. If you do following tasks in the allotted time, it means that you are well-prepared.
- [Task 1]({{< ref "/sop1/lab/l4/example1" >}}) (stages 1-3, 4-5 for L5) ~90 minutes

## Source codes presented in this tutorial

{{% codeattachments %}}
