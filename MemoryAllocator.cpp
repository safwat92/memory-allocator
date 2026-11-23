#include <iostream>
#include "MemoryAllocator.h"

void *MemoryAllocator::allocate(size_t bytes)
{
    // this function checks if there any free blocks that can reserve instead of
    // reserving a new memory block, if dind't find any it reserves a new block, calculate
    // address and amount of memory used

    if (bytes <= 0)
        return nullptr;

    // check for free blocks
    for (size_t i = 0; i < v.size(); i++)
    {
        if (!v[i].isFree || v[i].size < bytes)
            continue;

        void *address = v[i].address;
        size_t size = v[i].size;

        if (v[i].size == bytes)
        {
            // reserve block if it matches the needed bytes exactly
            v[i].isFree = false;
            return v[i].address;
        }

        // split the current block into the needed size
        v[i].size = bytes;
        v[i].isFree = false;

        // calculate metadata of the new splitted block
        void *newAddress = static_cast<byte *>(address) + bytes;
        size_t newSize = size - bytes;

        // create new block with the remaining size in the next position in vector
        v.insert(v.begin() + i + 1, {newAddress, newSize, true});

        return address;
    }

    if (BUFFER_SIZE - used < bytes)
        return nullptr;

    void *address = heap + used;

    v.push_back({address, bytes, false});

    used += bytes;

    return address;
}

void MemoryAllocator::deallocate(void *p)
{
    if (p == nullptr)
        return;

    for (auto &block : v)
    {
        if (block.address == p && !block.isFree)
        {
            block.isFree = true;
            break;
        }
    }
    coalesce();
}

void MemoryAllocator::coalesce()
{
    // this function merges any free blocks staying side by side into one block; instead
    // of reserving new block
    if (v.size() < 2)
        return;

    std::sort(v.begin(), v.end(), [](const MemoryBlock &a, const MemoryBlock &b)
              { return a.address < b.address; });

    for (size_t i = 0; i < v.size() - 1;)
    {
        void *expectedAddress = static_cast<byte *>(v[i].address) + v[i].size;
        if (v[i].isFree && v[i + 1].isFree && v[i + 1].address == expectedAddress)
        {
            v[i].size += v[i + 1].size;
            v.erase(v.begin() + i + 1);
        }
        else
        {
            i++;
        }
    }
}

void MemoryAllocator::reset()
{
    memset(heap, 0, sizeof(heap));
    v.clear();
    used = 0;
}

void MemoryAllocator::dumpMemory()
{
    std::cout << "=== Memory Map (Used: " << used << " / " << BUFFER_SIZE << " bytes) ===\n";

    size_t totalFree = 0;
    size_t largestFree = 0;

    for (size_t i = 0; i < v.size(); i++)
    {
        size_t offset = static_cast<byte *>(v[i].address) - heap;
        cout << "  Block: " << i << " | offset: " << offset
             << " | size: " << v[i].size << " | Address: " << v[i].address << " | status: " << (v[i].isFree ? "Free" : "Used") << endl;

        if (v[i].isFree)
        {
            totalFree += v[i].size;
            if (v[i].size > largestFree)
                largestFree = v[i].size;
        }
    }

    cout << "Total free: " << totalFree << "B | Largest Free block: " << largestFree << "B\n";
}

void *MemoryAllocator::reallocate(void *p, size_t new_size)
{
    for (size_t i = 0; i < v.size(); i++)
    {
        // check if block free
        if (p == v[i].address && !v[i].isFree)
        {
            if (new_size <= v[i].size)
                return nullptr;

            // check if the next block is empty
            if (i + 1 < v.size() && v[i + 1].isFree)
            {
                // check if the next block have the needed size exactly
                if (v[i + 1].size == new_size - v[i].size)
                {
                    // increase current block size & remove the next block
                    v[i].size += v[i + 1].size;
                    v.erase(v.begin() + i + 1);
                    return v[i].address;
                }
                else if (v[i + 1].size > new_size - v[i].size)
                {
                    // if the next block has greater block size than needed, add the needed size to current
                    // block , and substract it from the next block
                    size_t diff = new_size - v[i].size;
                    v[i].size += diff;
                    v[i + 1].size -= diff;
                    v[i + 1].address = static_cast<byte *>(v[i + 1].address) + diff;
                    return v[i].address;
                }
            }

            // if there is no free blocks found next to current block, allocate a new block, and
            // copy the data into the new allocated address
            void *new_block = allocate(new_size);
            // no enough space in the heap
            if (new_block == nullptr)
                return nullptr;

            std::memcpy(new_block, p, v[i].size);

            // deallocate the old block
            deallocate(p);

            return new_block;
        }
    }

    return nullptr;
}