#ifndef CORE_SINK_H
#define CORE_SINK_H

#include <stdbool.h>

#include "element.h"
#include "pipeline_context.h"

typedef struct Sink Sink;
typedef bool (*SinkPushFn)(Sink* self, const void* elem);
typedef bool (*SinkFlushFn)(Sink* self);
typedef bool (*SinkCloseFn)(Sink* self);

struct Sink {
    ElemType elem_type;
    bool failed;

    SinkPushFn push;
    SinkFlushFn flush;
    SinkCloseFn close;

    const PipelineContext* env;
};

static inline bool Push(Sink* sink, const void* elem) {
    if (!sink->failed) {
        sink->failed = !sink->push(sink, elem);
    }
    return !sink->failed;
}

static inline bool Flush(Sink* sink) {
    if (!sink->failed) {
        sink->failed = !sink->flush(sink);
    }
    return !sink->failed;
}

static inline bool CloseSink(Sink* sink) {
    const bool result_ok = !sink || !sink->close || sink->close(sink);
    if (sink) {
        *sink = (Sink){0};
    }
    return result_ok;
}

#endif
