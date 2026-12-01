# Generic data structures in C++

[![CI](https://github.com/Ruturaj54/Generic-Data-Structure-Programming/actions/workflows/ci.yml/badge.svg)](https://github.com/Ruturaj54/Generic-Data-Structure-Programming/actions/workflows/ci.yml)

Class templates for linked lists, a stack and a queue, written from scratch with raw pointers. Each file holds one template and a `main` that runs it with `int`, `char` and `float`, so the same code is exercised for different types.

## Build and run

```bash
make        # builds every demo into bin/
make run    # runs them
make asan   # runs them under AddressSanitizer, LeakSanitizer and UBSan
```

CI builds with `-Wall -Wextra -Werror`, runs every demo under the sanitizers and checks the position logic.

## What's here

| File | Structure | Insert first | Insert last | Insert at position | Delete first | Delete last |
| --- | --- | --- | --- | --- | --- | --- |
| [GenericSinglyLL.cpp](GenericSinglyLL.cpp) | Singly linear linked list | O(1) | O(n) | O(n) | O(1) | O(n) |
| [GenericDoublyLL.cpp](GenericDoublyLL.cpp) | Doubly linear linked list | O(1) | O(n) | O(n) | O(1) | O(n) |
| [GenericSinglyCircularLL.cpp](GenericSinglyCircularLL.cpp) | Singly circular list with a tail pointer | O(1) | O(1) | O(n) | O(1) | O(n) |
| [GenericDoublyCircularLL.cpp](GenericDoublyCircularLL.cpp) | Doubly circular list with a tail pointer | O(1) | O(1) | O(n) | O(1) | O(1) |
| [GenericStack.cpp](GenericStack.cpp) | Stack (LIFO) on a linked list | Push O(1) | | | Pop O(1) | |
| [GenericQueue.cpp](GenericQueue.cpp) | Queue (FIFO) on a linked list | | Enqueue O(n) | | Dequeue O(1) | |

Positions are 1-based. Inserting at position `count + 1` appends; deleting at `count` removes the last node. `CountNode` walks the list for the linked lists and returns a running count for the stack and queue.

## Design notes and limits

- Every class frees its nodes in its destructor, and copying is disabled so two objects can never free the same nodes.
- `Pop` and `dequeue` return `T`. On an empty structure they print a message and return a default-constructed `T`, because no sentinel such as `-1` works for every type.
- The queue walks to the end on every enqueue; a tail pointer would make it O(1).
- These are learning implementations: production code would use `std::list`, `std::stack` and `std::queue`.

## Fixes in December 2026

- `InsertAtPos(x, count)` appended instead of inserting before the last node, in all four lists.
- `CountNode` on an empty circular list dereferenced a null pointer (segfault).
- `DeleteAtPos(count + 1)` on the singly circular list deleted the first node and left `first` dangling (use after free).
- Insert-at-position allocated a node it then leaked on most paths in the doubly linked lists.
- No class freed its nodes; all now have destructors.
- `Stack::Pop` returned `int`, so a `Stack<float>` lost the fraction.
- `CountNode` was declared but never defined for the stack and queue.
- Files renamed from `Genric...1.cpp` to `Generic....cpp`.
