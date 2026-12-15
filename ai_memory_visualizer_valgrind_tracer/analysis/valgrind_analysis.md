# Valgrind Analysis

## Method
The supplied programs were compiled with the provided Makefile.
Valgrind 3.18.1 was run with --leak-check=full and --track-origins=yes.
The heap run also used --show-leak-kinds=all.
Captured evidence is in heap_valgrind.log, aliasing_valgrind.log,
and crash_valgrind.log. Source files were not modified.

## heap_example: lost ownership
Valgrind reports 6 bytes definitely lost in one block.
The allocation is person_new at heap_example.c:21, called from main:51.

This is Alice's name: five characters plus the terminating null byte.
person_free_partial frees only the Person. Its separately allocated
name remains allocated, and its usable owning reference is lost.
This is a memory leak, not an invalid read or a use-after-free.

Bob's name and Person are explicitly freed in the correct order.
The five allocations reported include library activity: the source
creates four application allocations, not five Person objects.
The observed total is 5 allocations, 4 frees, 4,138 bytes allocated.
Only 6 bytes remain allocated at normal exit.

## aliasing_example: use-after-free
The array is allocated at aliasing_example.c:12, called from main:30.
b = a creates a second reference to the same 20-byte block.
main frees that block at line 38.

| Diagnostic | Source | Object and cause |
| --- | --- | --- |
| Invalid read of size 4 | line 42 | b[2], 8 bytes into the freed array |
| Invalid write of size 4 | line 44 | b[3], 12 bytes into the freed array |
| Invalid read of size 4 | line 45 | printing b[3] reads the freed array again |

The offsets match indices multiplied by the observed 4-byte int size.
All three accesses happen after the array's lifetime has ended.
There is one underlying lifetime mistake with three reported contexts.

Valgrind reports 0 bytes remaining and 3 errors from 3 contexts.
A program can free all allocations and still contain invalid accesses.
No uninitialized-memory diagnostic was reported in these captured runs.

## crash_example: null pointer dereference
Valgrind reports an invalid write of size 4 at crash_example.c:32,
to address 0x0, followed by SIGSEGV.

n is zero, so allocate_numbers returns NULL before reaching malloc.
nums[0] = 42 then attempts to write through that null pointer.
This is not a heap allocation failure in the observed path and not
a stack overflow.

The crash run reports 4,096 bytes still reachable, not definitely lost.
The captured log does not show that allocation's origin. It is
consistent with an output-library buffer, but the log alone does not
prove that origin. No numbers array was allocated on this path.

## Critical review of AI assistance
The initial AI summary described aliasing as "3 errors after free(a)".
That was correct but incomplete: it did not identify the second read
at line 45 or explain the offsets and the lack of a leak.
The table above supplies those missing details.

The normal and Valgrind runs also produced different values for b[2].
An explanation based only on the printed value would be misleading.
The source and allocation/free traces establish invalid lifetime,
regardless of whether the old value appears intact.
