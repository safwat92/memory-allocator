#include <stdio.h>
#include "allocator.h"

int main() {
    print_blocks();
    void* p = allocate(8);
    void* p2 = allocate(8);
    void* p3 = allocate(4);
    void* p4 = allocate(4);
    deallocate(p2);
    void* p5 = allocate(4);
    deallocate(p3);
    print_blocks();
    return 0;
}