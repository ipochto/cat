#include "as_blocks.h"

#include <assert.h>

#include "../core/span.h"
#include "file_reader.h"

enum { kBufferSize = 4096 };

typedef struct {
    FileReader reader;
    uint8_t buffer[kBufferSize];
    Span bytes;
} BlockReader;

static const void* AsBlocksNext(Iterator* iter);

static inline BlockReader* AsBlockReader(Iterator* iter) {
    assert(iter && iter->next == AsBlocksNext && iter->elem_type == kElemSpan);
    return (BlockReader*)AsFileReader(iter);
}

static const void* AsBlocksNext(Iterator* iter) {
    BlockReader* self = AsBlockReader(iter);
    FileReader* reader = &self->reader;
    const Span* result = NULL;

    while (!result && CurrentStream(reader)) {
        const size_t bytes_read = fread(self->buffer, 1, sizeof(self->buffer), reader->stream);
        if (bytes_read) {
            self->bytes = (Span){.data = self->buffer, .size = bytes_read};
            result = &self->bytes;
        }
        if (bytes_read < sizeof(self->buffer)) {
            FinishFile(reader);
        }
    }
    return result;
}

Iterator* AsBlocks(Iterator* source) {
    return MakeFileReader(source, kElemSpan, AsBlocksNext, ADAPTER_STATE(BlockReader));
}
