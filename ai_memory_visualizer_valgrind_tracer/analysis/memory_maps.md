# Memory Maps

## Scope and evidence
AI assistance: ChatGPT helped interpret the supplied C source and captured runtime output. The explanations below are checked against that source and the observed results. Programs were built with the provided Makefile and run without modifying their source.

Addresses below describe one observed run; addresses and frame layout are not guarantees of the C language. Stack frames are a conceptual model of this execution.

## 1. stack_example.c

### Objects and lifetimes
Each call to walk_stack has its own depth, max_depth, and marker.
marker equals depth * 10. The parent calls remain active while a child
runs, so their markers remain alive throughout the recursive descent.

Each call to dump_frame has separate label and depth parameters,
local_int, local_buf[16], and p_local. p_local points to that call's
local_int; it does not own a heap allocation. local_buf contains the
depth letter followed by a null byte. The other 14 bytes are not
initialized, but the program does not read them.

All these automatic objects end their lifetimes when their respective
function invocation returns. String literals have static storage duration.
No explicit malloc or free occurs in this source.

### Execution map
| Point | Active walk_stack calls | Current dump_frame |
| --- | --- | --- |
| enter 0 | depth 0, marker 0 | local_int 100, buffer "A" |
| enter 1 | depths 0,1; markers 0,10 | local_int 101, buffer "B" |
| enter 2 | depths 0,1,2; markers 0,10,20 | local_int 102, buffer "C" |
| enter 3 | depths 0,1,2,3; markers 0,10,20,30 | local_int 103, buffer "D" |
| exit 3 | depths 0,1,2,3 still active | new invocation, 103, "D" |
| exit 2 | depths 0,1,2 | new invocation, 102, "C" |
| exit 1 | depths 0,1 | new invocation, 101, "B" |
| exit 0 | depth 0 | new invocation, 100, "A" |

Every dump_frame call returns before the next recursive call begins.
Its locals therefore do not accumulate across recursion. At maximum
depth, four walk_stack calls coexist, together with the currently
executing dump_frame call and main.

In the captured run, marker addresses at depths 0 through 3 were:
0x7ffdfe6b42f4, 0x7ffdfe6b42c4, 0x7ffdfe6b4294, 0x7ffdfe6b4264.
These are distinct live objects. The enter and exit dump_frame calls at
a given depth reused addresses, but they are different object lifetimes.
Reusing an address does not keep a previous local object alive.

## 2. aliasing_example.c

### Allocation and ownership
main has automatic pointer objects a and b, and n = 5.
make_numbers has automatic arr, i, and parameter n. It allocates one
heap block of 5 * sizeof(int), observed as 20 bytes, initialized to:
[0, 11, 22, 33, 44].

Returning arr copies the pointer value to a. The local arr object ends
its lifetime on return, while the allocated array remains alive.
main is responsible for releasing the allocation.

### Execution map
| Point | a | b | Heap block |
| --- | --- | --- | --- |
| initial | NULL | NULL | none |
| make_numbers returns | points to H | NULL | H is alive |
| b = a | points to H | points to H | one shared array |
| before free | a[2] = 22 | b[2] = 22 | valid access |
| free(a) | dangling | dangling | H lifetime ended |
| read b[2] | no valid target | invalid read | already freed |
| write b[3] | no valid target | invalid write | already freed |

b = a copies an address, not an array. free(a) releases the single block
and invalidates access through all aliases. It does not assign NULL
to either pointer. The pointer variables themselves remain in scope,
but their former target is dead.

The normal run printed -1822243737 for b[2], while Valgrind's run
printed 22. Neither value makes the access valid: use-after-free is
undefined behavior. There is no guaranteed value or guaranteed crash.
Even displaying a dangling pointer is not a portable validity test.

## 3. heap_example.c (additional map)

alice and bob are automatic pointers in main. Each successful
person_new call creates two separate heap allocations: a Person and
its name buffer. On this run, each Person occupied 16 bytes including
padding; Alice's name occupied 6 bytes and Bob's occupied 4 bytes.

| Point | Alice allocations | Bob allocations |
| --- | --- | --- |
| both created | Person -> "Alice\0", age 30 | Person -> "Bob\0", age 41 |
| free(bob->name) | both alive | name freed, Person alive |
| free(bob) | both alive | both freed |
| person_free_partial(alice) | Person freed; 6-byte name leaked | both freed |

The name is not embedded in the Person allocation. Freeing the Person
does not recursively free its name. Once Alice's Person is freed,
the program has lost its usable reference to the name allocation.
The intended owner must free the name before freeing the Person.
The partial cleanup also leaks a successfully created person's name
on the allocation-failure branch.

## Critical review of AI assistance
The initial AI summary named the three bugs but omitted the stack
object lifetimes and the distinction between pointer-variable lifetime
and pointee lifetime. It was incomplete for this task.

Correction: the maps above explicitly separate these lifetimes.
In particular, enter and exit dump_frame calls create different locals
even when their addresses match; b remains a pointer variable after
free(a), but the array it formerly designated is no longer alive.
