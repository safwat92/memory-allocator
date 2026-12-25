#include "allocator.h"
#include <stdio.h>

static char memory_pool[POOL_SIZE];
static size_t used = 0;
block_header_t *head = NULL;

static void* create_block(size_t size, block_header_t* prev)
{
    size_t total_size = sizeof(block_header_t) + size;
    if (total_size > POOL_SIZE - used)
        return NULL;

    block_header_t *new_block = (block_header_t *)(memory_pool + used);
    new_block->size = size;
    new_block->is_free = false;
    new_block->next = NULL;

    if (prev == NULL) {
        head = new_block;
    } else {
        prev->next = new_block;
    }

    used += total_size;
    return (void *)(new_block + 1);
}

void *allocate(size_t size)
{
    if (size == 0)
        return NULL;

    if (head == NULL)
    {
        return create_block(size, NULL);
    }

    block_header_t *curr = head;
    block_header_t *prev = NULL;

    while (curr != NULL)
    {
        if (curr->is_free && curr->size >= size)
            break;

        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL)
    {
        return create_block(size, prev);
    }

    if (curr->size >= size + sizeof(block_header_t) + 1)
    {
        size_t remaining_size = curr->size - size - sizeof(block_header_t);

        block_header_t *remainder = (block_header_t *)((char *)(curr + 1) + size);
        remainder->size = remaining_size;
        remainder->is_free = true;
        remainder->next = curr->next;

        curr->size = size;
        curr->next = remainder;
    }

    curr->is_free = false;
    return (void *)(curr + 1);
}

void coalesce() {
    block_header_t* curr = head;
    while (curr != NULL && curr->next != NULL) {

        if (curr->is_free && curr->next->is_free) {
            curr->size += curr->next->size + sizeof(block_header_t);
            curr->next = curr->next->next;
        } else {
             curr = curr->next;
        }

    }
}

void deallocate(void *p)
{
    if (p == NULL)
        return;

    block_header_t *block_header_addr = (block_header_t *)p - 1;
    block_header_addr->is_free = true;

    coalesce();
}

void print_blocks()
{
    block_header_t *curr = head;

    if (curr == NULL)
    {
        printf("there are no blocks!\n");
        return;
    }

    int i = 1;
    while (curr != NULL)
    {
        printf("%d) size = %zu, is_free: %s\n",
               i++, curr->size, curr->is_free ? "true" : "false");
        curr = curr->next;
    }
    printf("total used memory: %zu\n", used);
}