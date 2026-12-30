#ifndef CORE_ALLOCATOR_H
#define CORE_ALLOCATOR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t* data;
    size_t capacity;
    size_t used;
} Arena;

Arena MakeArena(size_t capacity);
void ArenaReset(Arena* arena);
void ArenaDestroy(Arena* arena);

typedef void* (*AllocateFn)(void* ctx, size_t size, size_t alignment);

typedef struct {
    void* ctx;
    AllocateFn allocate;
} Allocator;

static inline void* Allocate(const Allocator* allocator, size_t size, size_t alignment) {
    return allocator->allocate(allocator->ctx, size, alignment);
}

Allocator MakeArenaAllocator(Arena* arena);

#endif
