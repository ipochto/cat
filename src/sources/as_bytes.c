#include "as_bytes.h"

#include <errno.h>
#include <stdio.h>

#include "../core/adapter.h"
#include "../core/span.h"
#include "input_files.h"

static Iterator ReadBytes(Iterator source);
static Iterator UnpackBytes(Iterator source);

Iterator AsBytes(Iterator source) {
    return (source.elem_type == kElemFile)   ? ReadBytes(source)
           : (source.elem_type == kElemSpan) ? UnpackBytes(source)
           : (source.elem_type == kElemByte) ? source
                                             : (Iterator){0};
}

typedef struct {
    AdapterState adapter;

    FILE* stream;
    uint8_t byte;
} ReadBytesState;

static const void* ReadBytesNext(void* ctx);

static Iterator ReadBytes(Iterator source) {
    Iterator iter = MakeAdapter(source, kElemByte, ReadBytesNext, ADAPTER_STATE(ReadBytesState));
    ReadBytesState* state = iter.ctx;
    if (state) {
        state->stream = NULL;
    }
    return iter;
}

static const void* ReadBytesNext(void* ctx) {
    ReadBytesState* state = ctx;
    bool done = false;

    while (!done && (state->stream || (state->stream = NextFile(&state->adapter.source)))) {
        const int byte = fgetc(state->stream);

        if (byte != EOF) {
            state->byte = (uint8_t)byte;
            done = true;
        } else {
            if (ferror(state->stream)) {
                ReportFileError(&state->adapter.source, errno);
            }
            state->stream = NULL;
        }
    }
    return done ? &state->byte : NULL;
}

typedef struct {
    AdapterState adapter;

    const uint8_t* current;
    size_t remaining;
} UnpackBytesState;

static const void* UnpackBytesNext(void* ctx);

static Iterator UnpackBytes(Iterator source) {
    Iterator iter = MakeAdapter(source, kElemByte, UnpackBytesNext, ADAPTER_STATE(UnpackBytesState));
    UnpackBytesState* state = iter.ctx;
    if (state) {
        state->remaining = 0;
    }
    return iter;
}

static const void* UnpackBytesNext(void* ctx) {
    UnpackBytesState* state = ctx;

    if (!state->remaining) {
        const Span* bytes = Next(&state->adapter.source);
        state->current = bytes ? bytes->data : NULL;
        state->remaining = bytes ? bytes->size : 0;
    }
    return state->remaining ? (state->remaining--, state->current++) : NULL;
}
