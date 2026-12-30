#include "as_blocks.h"

#include <errno.h>

#include "../core/adapter.h"
#include "../core/span.h"
#include "input_files.h"

enum { kBufferSize = 4096 };

typedef struct {
    AdapterState adapter;

    FILE* stream;
    uint8_t buffer[kBufferSize];
    Span bytes;
} AsBlocksState;

static const void* AsBlocksNext(void* ctx);

Iterator AsBlocks(Iterator source) {
    Iterator iter = MakeAdapter(source, kElemSpan, AsBlocksNext, ADAPTER_STATE(AsBlocksState));
    AsBlocksState* state = iter.ctx;
    if (state) {
        state->stream = NULL;
    }
    return iter;
}

static const void* AsBlocksNext(void* ctx) {
    AsBlocksState* state = ctx;
    bool done = false;

    while (!done && (state->stream || (state->stream = NextFile(&state->adapter.source)))) {
        const Span bytes = {.data = state->buffer,
                            .size = fread(state->buffer, 1, sizeof(state->buffer), state->stream)};

        if (bytes.size > 0) {
            state->bytes = bytes;
            done = true;
        }
        const bool fail = ferror(state->stream);

        if (fail) {
            ReportFileError(&state->adapter.source, errno);
        }
        if (fail || feof(state->stream)) {
            state->stream = NULL;
        }
    }
    return done ? &state->bytes : NULL;
}
