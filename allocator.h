#pragma once

#include <stdbool.h>
#include <stddef.h>

#define POOL_SIZE 512

typedef struct block_header_t {
    size_t size; 
    bool is_free; 
    struct block_header_t* next; 
} block_header_t;


static void* create_block(size_t size, block_header_t* prev);
void* allocate(size_t size);
void deallocate(void* p);
void coalesce();
void print_blocks();