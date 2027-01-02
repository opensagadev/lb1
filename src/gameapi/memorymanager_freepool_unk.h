#pragma once
// MemoryManager::FreePool, inline in memorymanager_unk.h. Apart so that a file
// with MEMORYMANAGER_FREEPOOL_LATER can have it emitted further down.

#include "memorymanager_unk.h"

inline void MemoryManager::FreePool(void *memory, u32 size, bool to_free_list) {
    if (memory == NULL) {
        return;
    }
    i32 rounded = (((i32)size - 1 > 0 ? (i32)size - 1 : 0) / 32 + 1) * 32;
    i32 index = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
    RemoveAlloc(memory, rounded);
    if (index < POOLS && !to_free_list) {
        ((PoolBlock *)memory)->next = pools[index];
        pools[index] = (PoolBlock *)memory;
        pool_blocks++;
        pool_counts[index]++;
        return;
    }
    i32 freed = AddToFreeList(memory, rounded);
    if (freed > largest_free) {
        largest_free = freed;
    }
}
