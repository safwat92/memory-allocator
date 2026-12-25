# Custom Memory Allocator (C)

A simple, lightweight heap memory allocator implemented in C from scratch using a static memory pool and an **in-band singly linked list** to manage metadata and allocations without relying on external dynamic structures.

## Why I Built This (Learning Goals)

This project is built purely for learning and hands-on experience rather than as a production-ready or professional-standard allocator, and it remains open to experimentation and future improvements. The goal was to dive deeper into how computers manage memory under the hood in Computer Science—specifically exploring:
- The practical difference between **Stack** and **Heap** memory.
- How memory layouts and segments are organized in a process.
- How dynamic memory allocators like `malloc` and `free` track, split, and reuse raw bytes using pointer arithmetic and metadata headers.

## Evolution: Out-of-Band to In-Band

This project started as a C++ prototype using an **out-of-band** approach, where block metadata (`address`, `size`, `isFree`) was tracked externally in a `std::vector<MemoryBlock>`.

While functional, that design had a major flaw: a memory allocator shouldn't rely on the standard library's heap (`std::vector` resizing, inserting, sorting, and erasing) to manage its own memory.

In the current C implementation, the allocator was redesigned to use **in-band metadata**, embedding each block's header directly inside the static `memory_pool` right before its payload:

| Aspect | Old Prototype (C++ / Out-of-Band) | Current Version (C / In-Band) |
| :--- | :--- | :--- |
| **Metadata Storage** | External `std::vector` on the system heap | Embedded `block_header_t` inside `memory_pool` |
| **Self-Contained** | No (depends on `std::vector` allocations) | Yes (zero external heap usage) |
| **Deallocation** | O(N) linear search + O(N log N) `std::sort` in `coalesce` | O(1) header lookup via pointer arithmetic (O(N) total with `coalesce()`) |
| **Memory Layout** | Contiguous payloads only | `[Header][Payload][Header][Payload]...` |

## How It Works

Instead of tracking allocated memory with an external array or vector, this allocator stores each block's metadata (`block_header_t`) directly inside the memory pool immediately before its payload:

```text
+-------------------+-------------------+-------------------+-------------------+
| Header (metadata) | Payload (User)    | Header (metadata) | Payload (User)    |
+-------------------+-------------------+-------------------+-------------------+
^                   ^
block_header_t*     void* (returned to user)
```

### Core Components

- **Static Memory Pool:** A fixed-size byte array (`memory_pool[POOL_SIZE]`) simulates the heap.
- **First-Fit Allocation (`allocate`):**
  - Traverses the linked list to find the first free block that fits the requested `size`.
  - **Block Splitting:** If a free block is significantly larger than needed (`size + sizeof(block_header_t) + 1`), it splits the block into an allocated block and a new free remainder block to minimize internal fragmentation.
  - If no suitable free block exists, a new block is appended at the end of the used pool space.
- **Deallocation (`deallocate`):**
  - Uses pointer arithmetic (`(block_header_t *)p - 1`) to step back from the user's payload pointer to the block header and marks `is_free = true`.
  - Calls `coalesce()` to merge adjacent free blocks.
- **Coalescing (`coalesce`):**
  - Scans the linked list and merges consecutive free blocks into a single larger block, reducing external fragmentation.
- **Inspection (`print_blocks`):**
  - Prints the current list of blocks, their sizes, free status, and total memory consumed from the pool.

## Limitations & Current Trade-offs

- **No Memory Alignment:** Requested sizes are not rounded up to 8/16-byte boundaries, which can cause unaligned memory accesses.
- **O(N) Allocation & Coalescing:** Uses a singly linked list with linear scans for both finding free blocks and coalescing.
- **Single-Threaded:** Not thread-safe; concurrent access from multiple threads will cause race conditions.

## Future Improvements

-  Add **8-byte / 16-byte memory alignment** for allocated payloads.
-  Upgrade to a **doubly linked list** or boundary tags to achieve **O(1)** bidirectional coalescing during `deallocate`.
-  Add **thread safety** using a `pthread_mutex_t` lock around allocator operations.
-  Implement `reallocate` and `callocate` equivalents by porting the `reallocate` logic from the original prototype.