#include "as_bytes.h"

#include <assert.h>

#include "../core/span.h"
#include "file_reader.h"

typedef struct {
    FileReader reader;
    uint8_t byte;
} ByteReader;

static const void* ReadBytesNext(Iterator* iter);

static inline ByteReader* AsByteReader(Iterator* iter) {
    assert(iter && iter->next == ReadBytesNext && iter->elem_type == kElemByte);
    return (ByteReader*)AsFileReader(iter);
}

static const void* ReadBytesNext(Iterator* iter) {
    ByteReader* self = AsByteReader(iter);
    FileReader* reader = &self->reader;
    const uint8_t* result = NULL;

    while (!result && CurrentStream(reader)) {
        const int byte = fgetc(reader->stream);
        if (byte != EOF) {
            self->byte = (uint8_t)byte;
            result = &self->byte;
        } else {
            FinishFile(reader);
        }
    }
    return result;
}

typedef struct {
    Adapter adapter;
    const uint8_t* current;
    size_t remaining;
} ByteUnpacker;

static const void* UnpackBytesNext(Iterator* iter);

static inline ByteUnpacker* AsByteUnpacker(Iterator* iter) {
    assert(iter && iter->next == UnpackBytesNext && iter->elem_type == kElemByte);
    return (ByteUnpacker*)AsAdapter(iter);
}

static const void* UnpackBytesNext(Iterator* iter) {
    ByteUnpacker* self = AsByteUnpacker(iter);
    const uint8_t* result = NULL;
    const Span* bytes;

    while (!self->remaining && (bytes = Next(self->adapter.source))) {
        self->current = bytes->data;
        self->remaining = bytes->size;
    }
    if (self->remaining) {
        result = self->current++;
        --self->remaining;
    }
    return result;
}

static Iterator* UnpackBytes(Iterator* source) {
    Iterator* iter = MakeAdapter(source, kElemByte, UnpackBytesNext, ADAPTER_STATE(ByteUnpacker));
    if (iter) {
        ByteUnpacker* self = AsByteUnpacker(iter);
        self->remaining = 0;
    }
    return iter;
}

Iterator* AsBytes(Iterator* source) {
    Iterator* result = NULL;

    if (source) {
        switch (source->elem_type) {
            case kElemFile:
                result = MakeFileReader(source, kElemByte, ReadBytesNext, ADAPTER_STATE(ByteReader));
                break;
            case kElemSpan:
                result = UnpackBytes(source);
                break;
            case kElemByte:
                result = source;
                break;
            default:
                Close(source);
                break;
        }
    }
    return result;
}
