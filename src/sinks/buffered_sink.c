#include "buffered_sink.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "../core/sink_adapter.h"
#include "../core/span.h"

enum { kOutputBufferCapacity = 4096 };

typedef struct {
    uint8_t bytes[kOutputBufferCapacity];
    size_t used;
} OutputBuffer;

struct BufferedSink {
    SinkAdapter adapter;
    OutputBuffer buffer;
};

static bool BufferedPush(Sink* sink, const void* elem);
static bool BufferedFlush(Sink* sink);

static inline struct BufferedSink* AsBufferedSink(Sink* sink) {
    assert(sink && sink->push == BufferedPush && sink->elem_type == kElemSpan);
    return (struct BufferedSink*)AsSinkAdapter(sink);
}

Sink* BufferedSink(Sink* target) {
    Sink* result = NULL;

    if (target && !target->failed && target->elem_type == kElemSpan) {
        result =
            MakeSinkAdapter(target, kElemSpan, BufferedPush, BufferedFlush, SINK_ADAPTER_STATE(struct BufferedSink));
        if (result) {
            AsBufferedSink(result)->buffer.used = 0;
        }
    } else {
        CloseSink(target);
    }
    return result;
}

static bool Drain(struct BufferedSink* self) {
    OutputBuffer* buffer = &self->buffer;
    const Span span = {.data = buffer->bytes, .size = buffer->used};
    buffer->used = 0;
    return !span.size || Push(self->adapter.target, &span);
}

static bool BufferedPush(Sink* sink, const void* elem) {
    struct BufferedSink* self = AsBufferedSink(sink);
    OutputBuffer* buffer = &self->buffer;
    const Span* span = elem;
    const uint8_t* current = span->data;
    size_t remaining = span->size;
    bool result_ok = true;

    while (result_ok && remaining) {
        const size_t space = sizeof(buffer->bytes) - buffer->used;
        const size_t count = remaining < space ? remaining : space;
        memcpy(buffer->bytes + buffer->used, current, count);
        buffer->used += count;
        current += count;
        remaining -= count;

        if (buffer->used == sizeof(buffer->bytes)) {
            result_ok = Drain(self);
        }
    }
    return result_ok;
}

static bool BufferedFlush(Sink* sink) {
    struct BufferedSink* self = AsBufferedSink(sink);
    return Drain(self) && Flush(self->adapter.target);
}
