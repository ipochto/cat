#include "allocator.h"

#include <stdalign.h>
#include <stdlib.h>

Arena MakeArena(size_t capacity) {
    uint8_t* data = capacity ? malloc(capacity) : NULL;

    return (Arena){.data = data, .capacity = data ? capacity : 0};
}

void ArenaReset(Arena* arena) { arena->used = 0; }
void ArenaDestroy(Arena* arena) {
    free(arena->data);
    *arena = (Arena){0};
}

static inline bool IsPowerOfTwo(size_t value) { return value != 0 && (value & (value - 1)) == 0; }

static void* ArenaAllocate(void* ctx, size_t size, size_t alignment) {
    Arena* arena = ctx;
    void* result = NULL;

    if (arena && arena->data && size > 0 && IsPowerOfTwo(alignment) && alignment <= alignof(max_align_t)) {
        const size_t padding = (alignment - arena->used % alignment) % alignment;
        const size_t available = (arena->used < arena->capacity) ? arena->capacity - arena->used : 0;

        if (size <= available && padding <= available - size) {
            result = arena->data + arena->used + padding;
            arena->used += padding + size;
        }
    }
    return result;
}

Allocator MakeArenaAllocator(Arena* arena) { return (Allocator){.ctx = arena, .allocate = ArenaAllocate}; }
