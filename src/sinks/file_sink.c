#include "file_sink.h"

#include <assert.h>
#include <errno.h>
#include <stdalign.h>

#include "../core/span.h"

struct FileSink {
    Sink base;
    FILE* stream;
};

static bool PushStream(Sink* sink, const void* elem);
static bool FlushStream(Sink* sink);

static inline struct FileSink* AsFileSink(Sink* sink) {
    assert(sink && sink->push == PushStream && sink->elem_type == kElemSpan);
    return (struct FileSink*)sink;
}

Sink* FileSink(FILE* stream, const PipelineContext* env) {
    struct FileSink* self = Allocate(&env->allocator, sizeof(struct FileSink), alignof(struct FileSink));
    if (self) {
        *self = (struct FileSink){
            .base = {.elem_type = kElemSpan, .push = PushStream, .flush = FlushStream, .env = env},
            .stream = stream,
        };
    } else {
        Report(&env->reporter, "FileSink", ENOMEM);
    }
    return self ? &self->base : NULL;
}

static bool PushStream(Sink* sink, const void* elem) {
    struct FileSink* self = AsFileSink(sink);
    const Span* span = elem;
    const bool result_ok = !span->size || fwrite(span->data, 1, span->size, self->stream) == span->size;
    if (!result_ok) {
        Report(&sink->env->reporter, "write error", errno);
    }
    return result_ok;
}

static bool FlushStream(Sink* sink) {
    struct FileSink* self = AsFileSink(sink);
    const bool result_ok = fflush(self->stream) == 0;
    if (!result_ok) {
        Report(&sink->env->reporter, "write error", errno);
    }
    return result_ok;
}
